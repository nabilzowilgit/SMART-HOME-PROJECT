#include "../../SERV/std_types.h"
#include "../../MCAL/DIO/dio_init.h"
#include "../../MCAL/TIMER/TIMER0/Tim_Init.h"
#include "DIMMER_Lamp.h"

void DIMlAMP_Init(void){
	TIM0_init(PWM_FAST);
	DIMLamp_brightness(0);
}

void DIMLamp_brightness(uint16 per){
	if(per > 100) per = 100;

	if(per == 0){
		TIM0_ChangeOC(DISCONNECT_OC0);
		DIO_vidSetPinVal(PB3, LOW_PIN);
	}
	else{
		TIM0_SetTimComp((uint8)((per * 255UL) / 100UL));
		TIM0_ChangeOC(FPWM_CLR_OC0_OnComp_SET_AtBottom);
	}
}
