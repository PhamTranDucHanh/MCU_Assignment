/*
 * display.h
 *
 *  Created on: Dec 12, 2025
 *      Author: HANH
 */

#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_

#include "traffic_light.h"
#include "main.h"


#define seg_timer 	8
#define blink_timer 9
#define seg_dur		250
#define blink_dur	500

void displayNumbers(int num1, int num2, traffic_state state);

void displayChecking();

// Hàm chuyển đổi traffic_state sang tên mode và ý nghĩa
const char* getModeName(traffic_state state);
const char* getModeDesc(traffic_state state);

void numbersOff();
void displayRed_Green();
void displayRed_Yellow();
void displayGreen_Red();
void displayYellow_Red();
void displayNone();
void displayAllRed();
void displayAllGreen();
void displayAllYellow();
void displayAll();

#endif /* INC_DISPLAY_H_ */
