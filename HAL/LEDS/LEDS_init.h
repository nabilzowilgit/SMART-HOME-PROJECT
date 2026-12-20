#ifndef HAL_LEDS_LEDS_INIT_H_
#define HAL_LEDS_LEDS_INIT_H_

#include "../../SERV/std_types.h"

#define LED1	0
#define LED2	1
#define LED3	2
#define LED4	3
#define LED5	4

#define LEDS_COUNT	5

#define LED_ON		1
#define LED_OFF		0

void LEDS_voidInit(uint8 led);
void LEDS_voidInitAll(void);
void LEDS_voidSwitch(uint8 led, uint8 state);

#endif
