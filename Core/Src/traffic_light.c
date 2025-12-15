/*
 * traffic_light.c
 *
 *  Created on: Dec 12, 2025
 *      Author: HUANMINH
 */

#include "traffic_light.h"

#define fsm_timer 		6
#define time_out_timer	7
#define fsm_dur			1000
#define time_out_dur	15000

//#define mode_butt		0
//#define change_butt 	1
//#define set_butt		2

#define red_default		5
#define green_default	3
#define yellow_default	2

traffic_state fsm_current_state = INIT;

int RED_DUR = red_default;
int GREEN_DUR = green_default;
int YELLOW_DUR = yellow_default;

int tempGreen;
int tempYellow;
int tempRed;

int backupRed;
int backupGreen;
int backupYellow;

int count1 = red_default;
int count2 = green_default;  //default value
void restore_duration(){
	RED_DUR = backupRed;
	GREEN_DUR = backupGreen;
	YELLOW_DUR = backupYellow;
}

void traffic_light(){
	switch (fsm_current_state){
		case INIT:
			timerSet(fsm_timer, fsm_dur);
			displayNone();
			count1 = RED_DUR;
			count2 = GREEN_DUR;

			fsm_current_state = RED_GREEN;
			displayNumbers(count1, count2, fsm_current_state);
			break;
		case RED_GREEN:
			displayRed_Green();
			if(timerFlag(fsm_timer)){
				timerSet(fsm_timer, fsm_dur);
				count1--;
				count2--;
				displayNumbers(count1, count2, fsm_current_state);
			}

			if (isButtonPressed(&mode_button)){
				displayNone();
				backupRed = tempRed = RED_DUR;
				backupGreen = tempGreen = GREEN_DUR;
				backupYellow = tempYellow = YELLOW_DUR;
				fsm_current_state = MAN_RED;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(RED_DUR, RED_DUR, fsm_current_state);
			}
			if (isButtonLongPressed(&set_button)){
				GREEN_DUR = green_default;
				RED_DUR = red_default;
				YELLOW_DUR = yellow_default;
				fsm_current_state = INIT;
			}
			if (count2 <= 0){
				count2 = YELLOW_DUR;
				fsm_current_state = RED_YELLOW;
				displayNumbers(count1, count2, fsm_current_state);
			}
			break;
		case RED_YELLOW:
			displayRed_Yellow();
			if(timerFlag(fsm_timer)){
				timerSet(fsm_timer, fsm_dur);
				count1--;
				count2--;
				displayNumbers(count1, count2, fsm_current_state);
			}

			if (isButtonPressed(&mode_button)){
				displayNone();
				backupRed = tempRed = RED_DUR;
				backupGreen = tempGreen = GREEN_DUR;
				backupYellow = tempYellow = YELLOW_DUR;
				fsm_current_state = MAN_RED;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(RED_DUR, RED_DUR, fsm_current_state);
			}
			if (isButtonLongPressed(&set_button)){
				GREEN_DUR = green_default;
				RED_DUR = red_default;
				YELLOW_DUR = yellow_default;
				fsm_current_state = INIT;
			}
			if (count1 <= 0 || count2 <= 0){
				count1 = GREEN_DUR;
				count2 = RED_DUR;
				fsm_current_state = GREEN_RED;
				displayNumbers(count1, count2, fsm_current_state);
			}
			break;
		case GREEN_RED:
			displayGreen_Red();
			if(timerFlag(fsm_timer)){
				timerSet(fsm_timer, fsm_dur);
				count1--;
				count2--;
				displayNumbers(count1, count2, fsm_current_state);
			}

			if (isButtonPressed(&mode_button)){
				displayNone();
				backupRed = tempRed = RED_DUR;
				backupGreen = tempGreen = GREEN_DUR;
				backupYellow = tempYellow = YELLOW_DUR;
				fsm_current_state = MAN_RED;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(RED_DUR, RED_DUR, fsm_current_state);
			}
			if (isButtonLongPressed(&set_button)){
				GREEN_DUR = green_default;
				RED_DUR = red_default;
				YELLOW_DUR = yellow_default;
				fsm_current_state = INIT;
			}
			if (count1 <= 0){
				count1 = YELLOW_DUR;
				fsm_current_state = YELLOW_RED;
				displayNumbers(count1, count2, fsm_current_state);
			}
			break;
		case YELLOW_RED:
			displayYellow_Red();
			if(timerFlag(fsm_timer)){
				timerSet(fsm_timer, fsm_dur);
				count1--;
				count2--;
				displayNumbers(count1, count2, fsm_current_state);
			}

			if (isButtonPressed(&mode_button)){
				displayNone();
				backupRed = tempRed = RED_DUR;
				backupGreen = tempGreen = GREEN_DUR;
				backupYellow = tempYellow = YELLOW_DUR;
				fsm_current_state = MAN_RED;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(RED_DUR, RED_DUR, fsm_current_state);
			}
			if (isButtonLongPressed(&set_button)){
				GREEN_DUR = green_default;
				RED_DUR = red_default;
				YELLOW_DUR = yellow_default;
				fsm_current_state = INIT;
			}
			if (count1 <= 0 || count2 <= 0){
				count1 = RED_DUR;
				count2 = GREEN_DUR;
				fsm_current_state = RED_GREEN;
				displayNumbers(count1, count2, fsm_current_state);
			}
			break;
		case MAN_RED:
			displayAllRed();
			if (isButtonPressed(&change_button)){
				if(tempRed == 100) tempRed = 1;
				else tempRed++;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(tempRed, tempRed, fsm_current_state);
			}
			if (isButtonLongPressed(&change_button)){
				if(tempRed == 1) tempRed = 100;
				else tempRed--;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(tempRed, tempRed, fsm_current_state);
			}

			if (isButtonPressed(&set_button)){
				RED_DUR = tempRed;
				displayNone();
				fsm_current_state = MAN_GREEN;			//Khi set xong chuyển luôn sang manual tiếp theo
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(tempGreen, tempGreen, fsm_current_state);
			}
			if (isButtonPressed(&mode_button)) {
				displayNone();
				fsm_current_state = MAN_GREEN;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(tempGreen, tempGreen, fsm_current_state);
			}
			if (timerFlag(time_out_timer)){
				timerSet(fsm_timer, fsm_dur);
				fsm_current_state = CHECK_DUR;
				displayChecking();
			}
			break;
		case MAN_GREEN:
			displayAllGreen();
			if (isButtonPressed(&change_button)){
				if(tempGreen == 100) tempGreen = 1;
				else tempGreen++;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(tempGreen, tempGreen, fsm_current_state);
			}
			if (isButtonLongPressed(&change_button)){
				if(tempGreen == 1) tempGreen = 100;
				else tempGreen--;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(tempGreen, tempGreen, fsm_current_state);
			}

			if (isButtonPressed(&set_button)){
				GREEN_DUR = tempGreen;
				displayNone();
				fsm_current_state = MAN_YELLOW;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(tempYellow, tempYellow, fsm_current_state);
			}

			if (isButtonPressed(&mode_button)) {
				displayNone();
				fsm_current_state = MAN_YELLOW;
				displayNumbers(tempYellow, tempYellow, fsm_current_state);
			}
			if (timerFlag(time_out_timer)){
				timerSet(fsm_timer, fsm_dur);
				fsm_current_state = CHECK_DUR;
				displayChecking();
			}
			break;
		case MAN_YELLOW:
			displayAllYellow();
			if (isButtonPressed(&change_button)){
				if(tempYellow == 100) tempYellow = 1;
				else tempYellow++;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(tempYellow, tempYellow, fsm_current_state);
			}
			if (isButtonLongPressed(&change_button)){
				if(tempYellow == 1) tempYellow = 100;
				else tempYellow--;
				timerSet(time_out_timer, time_out_dur);
				displayNumbers(tempYellow, tempYellow, fsm_current_state);
			}

			if (isButtonPressed(&set_button)){
				YELLOW_DUR = tempYellow;
				displayNone();
				timerSet(fsm_timer, fsm_dur);
				fsm_current_state = CHECK_DUR;
				displayChecking();
			}
			if (isButtonPressed(&mode_button)){
				displayNone();
				timerSet(fsm_timer, fsm_dur);
				fsm_current_state = CHECK_DUR;
				displayChecking();
			}
			if (timerFlag(time_out_timer)){
				timerSet(fsm_timer, fsm_dur);
				fsm_current_state = CHECK_DUR;
				displayChecking();
			}
			break;
		case CHECK_DUR:
			displayNone();
			if (RED_DUR < 3 || GREEN_DUR < 2 || YELLOW_DUR < 1
				|| (RED_DUR - GREEN_DUR != YELLOW_DUR) )
			{
				restore_duration();
			}

			if (timerFlag(fsm_timer)){
				fsm_current_state = INIT;
			}
			break;
		default:
			break;
	}
}

