#include "../../SERV/std_types.h"
#include "../../SERV/bit_math.h"

#include "../../MCAL/DIO/dio_init.h"

#include "LEDS_init.h"

extern uint8 LEDS_au8Pins[LEDS_COUNT];

void LEDS_voidInit(uint8 led)
{
	if(led < LEDS_COUNT)
	{
		DIO_vidSetPinDir(LEDS_au8Pins[led], OUTPUT_PIN);
		DIO_vidSetPinVal(LEDS_au8Pins[led], LOW_PIN);
	}
}

void LEDS_voidInitAll(void)
{
	for(uint8 led = 0; led < LEDS_COUNT; led++)
	{
		LEDS_voidInit(led);
	}
}

void LEDS_voidSwitch(uint8 led, uint8 state)
{
	if(led < LEDS_COUNT)
	{
		DIO_vidSetPinVal(LEDS_au8Pins[led], (state == LED_ON) ? HIGH_PIN : LOW_PIN);
	}
}
