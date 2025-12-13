/*
 * tasks.h
 *
 *  Created on: Dec 11, 2025
 *      Author: HANH
 */

#ifndef INC_TASKS_H_
#define INC_TASKS_H_
#include "main.h"
#include "buttons.h"

void task_toggle_LED1();
void task_toggle_LED2();

void get_mode_button();
void test_mode_button();
void test_mode_button_long();

void get_change_button();
void test_change_button();
void test_change_button_long();

void get_set_button();
void test_set_button();
void test_set_button_long();

#endif /* INC_TASKS_H_ */
