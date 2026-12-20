#ifndef HAL_BUZZER_BUZZER_INIT_H_
#define HAL_BUZZER_BUZZER_INIT_H_

#include "../../SERV/std_types.h"
#include "../../MCAL/DIO/dio_init.h"

#define BUZZER_PIN		PD6
#define ALARM_LED_PIN	PD7

void BUZZER_voidInit(void);
void BUZZER_voidOn(void);
void BUZZER_voidOff(void);
void BUZZER_voidToggle(void);

#endif
