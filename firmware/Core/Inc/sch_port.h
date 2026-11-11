#ifndef SCH_PORT_H
#define SCH_PORT_H
#include <stdint.h>

#ifdef SCH_HOST_TEST
static inline uint32_t SCH_Lock(void)          { return 0u; }
static inline void     SCH_Unlock(uint32_t m)  { (void)m; }
#else
#include "main.h"               /* CubeMX header: pulls in CMSIS core */
/* Save PRIMASK, disable IRQs; restoring PRIMASK makes it nest-safe */
static inline uint32_t SCH_Lock(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}
static inline void SCH_Unlock(uint32_t primask) {
    __set_PRIMASK(primask);
}
#endif
#endif
