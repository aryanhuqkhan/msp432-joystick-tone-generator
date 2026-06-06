//Iyad shishnieh 101195071

#include <stdint.h>
#include "BSP.h"
#include "msp.h"
#include "CortexM.h"
#include "msp432p401r.h"



void frequencyChane(int freq){

	uint32_t PWMCycles = (uint32_t)(3000000/freq);
	BSP_Buzzer_Set(512);
  TA0CCR0 = PWMCycles - 1;
	
	}
int main(void) {
	WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD; // in this part the Watchdog timer isdisabled. 
	BSP_Buzzer_Init(512);
	BSP_Joystick_Init();
	
	
	while(1){
		
		uint16_t x;         
		uint16_t y;
		uint8_t select;


		BSP_Joystick_Input(&x, &y, &select);

		while(((x>341)&&(x<682))&&((y>341)&&(y<682))){
			BSP_Joystick_Input(&x, &y, &select);
			BSP_Buzzer_Set(0);
			}//this is the quadrant 0 polling
		
		if ((x>682)&&(x<1023)&&(y<341)){
			frequencyChane(1760);
		}// this is the quadrant 8

		else if ((x>682)&&(x<1023)&&(y>341)&&(y<682)){
			
			frequencyChane(1319);
		} //this is the quadrant5
		else if ((x>682)&&(x<1023)&&(y>682)&&(y<1023)){
			
			frequencyChane(1109);
		} //this is the quadrant3


		else if ((x>341)&&(x<682)&&(y<341)){
			frequencyChane(1661);
		}//this is the quadrant 7

		else if ((x>341)&&(x<682)&&(y>682)&&(y<1023)){
			frequencyChane(988);
		} 		//this is the quadrant 2
		
		else if ((x<341) && (y<341)){
		
			frequencyChane(1480);
		} //this is the quadrant 6
		
		else if ((x<341) && (y>341) && (y<682)){
			
			frequencyChane(1175);
		} // this is the quadrant 4
		else if ((x<341) && (y>682) && (y<1023)){
			frequencyChane(880);
		} //this is the quadrant 1

	}
}
