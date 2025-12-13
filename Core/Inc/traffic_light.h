/*
 * lab3_fsm.h
 *
 *  Created on: Sep 20, 2025
 *      Author: HUANMINH
 */

#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

typedef enum{
    INIT,
    RED_GREEN,
    RED_YELLOW,
    GREEN_RED,
    YELLOW_RED,
    MAN_RED,
    MAN_GREEN,
    MAN_YELLOW,
    CHECK_DUR
} traffic_state;

#include "main.h"


void traffic_light();

#endif /* INC_TRAFFIC_LIGHT_H_ */
