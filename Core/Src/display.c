/*
 * display.c
 *
 *  Created on: Dec 12, 2025
 *      Author: HANH
 */

#include "display.h"

// Hàm chuyển đổi state sang tên mode và ý nghĩa
const char* getModeName(traffic_state state) {
	switch(state) {
		case INIT: return "1";
		case RED_GREEN: return "1";
		case RED_YELLOW: return "1";
		case GREEN_RED: return "1";
		case YELLOW_RED: return "1";
		case MAN_RED: return "2";
		case MAN_GREEN: return "3";
		case MAN_YELLOW: return "4";
		case CHECK_DUR: return "5";
		default: return "?";
	}
}

const char* getModeDesc(traffic_state state) {
	switch(state) {
		case INIT: return "INIT";
		case RED_GREEN: return "AUTO";
		case RED_YELLOW: return "AUTO";
		case GREEN_RED: return "AUTO";
		case YELLOW_RED: return "AUTO";
		case MAN_RED: return "Modi-RED";
		case MAN_GREEN: return "Modi-GREE";
		case MAN_YELLOW: return "Modi-YEL";
		case CHECK_DUR: return "CHECK";
		default: return "?";
	}
}

void displayNumbers(int num1, int num2, traffic_state state) {
    char line1[17] = {0};
    char line2[17] = {0};
    // Format dòng 1
    snprintf(line1, sizeof(line1), "W1:%ds|W2:%ds", num1, num2);
    // Đệm khoảng trắng nếu chuỗi ngắn
    for (int i = strlen(line1); i < 16; ++i) line1[i] = ' ';
    line1[16] = 0;
    // Format dòng 2
    snprintf(line2, sizeof(line2), "Mode:%s|%s", getModeName(state), getModeDesc(state));
    for (int i = strlen(line2); i < 16; ++i) line2[i] = ' ';
    line2[16] = 0;
    lcd_goto_XY(1, 0);
    lcd_send_string(line1);
    lcd_goto_XY(2, 0);
    lcd_send_string(line2);
}

void displayChecking(){
	char line1[17] = {0};
    char line2[17] = {0};
    // Format dòng 1
    snprintf(line1, sizeof(line1), "...Checking...");
    // Đệm khoảng trắng nếu chuỗi ngắn
    for (int i = strlen(line1); i < 16; ++i) line1[i] = ' ';
    line1[16] = 0;
    // Format dòng 2 (blank)
    for (int i = strlen(line2); i < 16; ++i) line2[i] = ' ';
    line2[16] = 0;
    lcd_goto_XY(1, 0);
    lcd_send_string(line1);
    lcd_goto_XY(2, 0);
    lcd_send_string(line2);
}

void numbersOff (){

}
void displayRed_Green(){  //W1_W2
	  HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, SET);
	  HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, SET);  //RED

	  HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, RESET);
	  HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, SET);  //GREEN
}

void displayRed_Yellow(){
	  HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, SET);
	  HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, SET);  //RED

	  HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, SET);
	  HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, RESET);  //YELLOW
}

void displayGreen_Red(){
	  HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, RESET);
	  HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, SET);  //GREEN

	  HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, SET);
	  HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, SET);  //RED
}

void displayYellow_Red(){
	  HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, SET);
	  HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, RESET);  //YELLOW

	  HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, SET);
	  HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, SET);  //RED
}


void displayNone(){
	  HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, RESET);
	  HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, RESET);  //OFF

	  HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, RESET);
	  HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, RESET);  //OFF
}

void displayAllRed(){
	if(timerFlag(blink_timer)){
		timerSet(blink_timer, blink_dur);
		HAL_GPIO_TogglePin(A1_GPIO_Port, A1_Pin);
		HAL_GPIO_TogglePin(B1_GPIO_Port, B1_Pin);  //Toggle OFF & RED

		HAL_GPIO_TogglePin(A2_GPIO_Port, A2_Pin);
		HAL_GPIO_TogglePin(B2_GPIO_Port, B2_Pin);  //Toggle OFF & RED
	}
}

void displayAllGreen(){
	if(timerFlag(blink_timer)){
		timerSet(blink_timer, blink_dur);
		HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, RESET);
		HAL_GPIO_TogglePin(B1_GPIO_Port, B1_Pin);    //Toggle GREEN & OFF

		HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, RESET);
		HAL_GPIO_TogglePin(B2_GPIO_Port, B2_Pin);    //Toggle GREEN & OFF
	}
}

void displayAllYellow(){
	if(timerFlag(blink_timer)){
		timerSet(blink_timer, blink_dur);
		HAL_GPIO_TogglePin(A1_GPIO_Port, A1_Pin);		//Toggle OFF & YELLOW
		HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, RESET);  //YELLOW

		HAL_GPIO_TogglePin(A2_GPIO_Port, A2_Pin);		//Toggle OFF & YELLOW
		HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, RESET);  //YELLOW
	}
}

void displayAll(){    //OFF TEMPORARY
	  HAL_GPIO_WritePin(A1_GPIO_Port, A1_Pin, RESET);
	  HAL_GPIO_WritePin(B1_GPIO_Port, B1_Pin, RESET);  //OFF

	  HAL_GPIO_WritePin(A2_GPIO_Port, A2_Pin, RESET);
	  HAL_GPIO_WritePin(B2_GPIO_Port, B2_Pin, RESET);  //OFF
}
