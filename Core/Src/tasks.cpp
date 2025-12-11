/*
 * tasks.cpp
 *
 *  Created on: Dec 11, 2025
 *      Author: HANH
 */


#include "tasks.h"

void getButton(){
	getKeyInput(&button0);
}
void testButton(){
	  if (isButtonPressed(&button0)){
		  HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);
	  }
}
