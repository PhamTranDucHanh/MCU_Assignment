/*
 * tasks.cpp
 *
 *  Created on: Dec 11, 2025
 *      Author: HANH
 */


#include "tasks.h"

void task_toggle_LED1 (){
	HAL_GPIO_TogglePin(LED_1_GPIO_Port, LED_1_Pin);
}
void task_toggle_LED2 (){
	HAL_GPIO_TogglePin(LED_2_GPIO_Port, LED_2_Pin);
}

void get_mode_button(){
	getKeyInput(&mode_button);
}
void test_mode_button(){
	  if (isButtonPressed(&mode_button)){
		  HAL_GPIO_TogglePin(LED_1_GPIO_Port, LED_1_Pin);
	  }
}
void test_mode_button_long(){
	  if (isButtonLongPressed(&mode_button)){
		  HAL_GPIO_TogglePin(LED_1_GPIO_Port, LED_1_Pin);
	  }
}

void get_change_button(){
	getKeyInput(&change_button);
}
void test_change_button(){
	  if (isButtonPressed(&change_button)){
		  HAL_GPIO_TogglePin(LED_1_GPIO_Port, LED_1_Pin);
	  }
}

void test_change_button_long(){
	  if (isButtonLongPressed(&change_button)){
		  HAL_GPIO_TogglePin(LED_1_GPIO_Port, LED_1_Pin);
	  }
}

void get_set_button(){
	getKeyInput(&set_button);
}
void test_set_button(){
	  if (isButtonPressed(&set_button)){
		  HAL_GPIO_TogglePin(LED_1_GPIO_Port, LED_1_Pin);
	  }
}

void test_set_button_long(){
	  if (isButtonLongPressed(&set_button)){
		  HAL_GPIO_TogglePin(LED_1_GPIO_Port, LED_1_Pin);
	  }
}
