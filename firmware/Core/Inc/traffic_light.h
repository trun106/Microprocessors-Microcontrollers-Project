/*
 * traffic_light.h
 *
 *  Created on: Nov 14, 2026
 *      Author: trungvu
 */

#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#define OFF     0
#define RED     1
#define GREEN   2
#define AMBER   3
#define YELLOW  3

void traffic_init(void);
void traffic_set(int road, int color);

#endif /* INC_TRAFFIC_LIGHT_H_ */
