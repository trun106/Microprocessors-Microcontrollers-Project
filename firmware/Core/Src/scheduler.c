/* scheduler_o1.c - cooperative scheduler, O(1) update
 * Tasks are kept SORTED by due time; each Delay is stored RELATIVE to the
 * task in front of it (a delta list). SCH_Update() only touches the head.
 * Example: A every 2 s, B every 3 s  ->  [A: 2 s, B: 1 s]                  */
#include <string.h>
#include "scheduler.h"
#include "sch_port.h"

typedef struct {
    void   (*pTask)(void);
    uint32_t Delay;         /* ticks AFTER the previous task in the list */
    uint32_t Period;        /* ticks between runs, 0 = one-shot          */
    uint8_t  RunMe;         /* only meaningful for the head              */
    uint32_t TaskID;
} sTask;

static sTask    SCH_tasks_G[SCH_MAX_TASKS];   /* [0] = next task due */
static uint8_t  SCH_count = 0;
static uint32_t newTaskID = 0;

static uint32_t Get_New_Task_ID(void) {
    if (++newTaskID == NO_TASK_ID) newTaskID++;
    return newTaskID;
}

void SCH_Init(void) {
    memset(SCH_tasks_G, 0, sizeof(SCH_tasks_G));
    SCH_count = 0;
    newTaskID = 0;
}

/* O(1): runs in the ISR, looks at the head only */
void SCH_Update(void) {
    if (SCH_count == 0) return;
    if (SCH_tasks_G[0].Delay > 0) SCH_tasks_G[0].Delay--;
    if (SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;
}

/* Sorted insert, O(N). Equal due times keep FIFO order ('<=' below). */
static uint32_t Insert(void (*pF)(void), uint32_t delay, uint32_t period, uint32_t id) {
    uint32_t m = SCH_Lock();
    if (SCH_count >= SCH_MAX_TASKS) {           /* check capacity first */
        SCH_Unlock(m);
        return NO_TASK_ID;
    }
    uint8_t  idx = 0;
    uint32_t sum = 0;
    while (idx < SCH_count && sum + SCH_tasks_G[idx].Delay <= delay) {
        sum += SCH_tasks_G[idx].Delay;
        idx++;
    }
    for (uint8_t i = SCH_count; i > idx; i--)   /* shift the WHOLE record */
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];    /* (RunMe included)       */
    sTask *t  = &SCH_tasks_G[idx];
    t->pTask  = pF;
    t->Delay  = delay - sum;
    t->Period = period;
    t->TaskID = id;
    t->RunMe  = (idx == 0 && t->Delay == 0);    /* new head, already due */
    if (idx < SCH_count)                        /* successor now waits   */
        SCH_tasks_G[idx + 1].Delay -= t->Delay; /* relative to us        */
    SCH_count++;
    SCH_Unlock(m);
    return id;
}

uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    uint32_t m  = SCH_Lock();
    uint32_t id = Get_New_Task_ID();
    SCH_Unlock(m);
    return Insert(pFunction, DELAY, PERIOD, id);
}

void SCH_Dispatch_Tasks(void) {
    while (SCH_count > 0 && SCH_tasks_G[0].RunMe) {
        sTask t = SCH_tasks_G[0];               /* copy: the list may change */
        t.pTask();                              /* run to completion         */
        /* Delete fails if the task deleted itself -> do not re-insert */
        if (SCH_Delete_Task(t.TaskID) && t.Period > 0)
            Insert(t.pTask, t.Period, t.Period, t.TaskID);   /* same ID */
    }
}

/* O(N): search by ID; the successor inherits the deleted task's Delay */
uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID) return 0;
    uint8_t found = 0;
    uint32_t m = SCH_Lock();
    for (uint8_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID != taskID) continue;
        if (i + 1 < SCH_count) {
            SCH_tasks_G[i + 1].Delay += SCH_tasks_G[i].Delay;   /* hand over */
            SCH_tasks_G[i + 1].RunMe = (i == 0 && SCH_tasks_G[i + 1].Delay == 0);
        }
        for (uint8_t j = i; j + 1 < SCH_count; j++)
            SCH_tasks_G[j] = SCH_tasks_G[j + 1];
        SCH_count--;
        memset(&SCH_tasks_G[SCH_count], 0, sizeof(sTask));
        found = 1;
        break;
    }
    SCH_Unlock(m);
    return found;
}
