#include "../../SERV/std_types.h"
#include "../../MCAL/DIO/dio_init.h"

#include "BUZZER_init.h"

void BUZZER_voidInit(void)
{
	DIO_vidSetPinDir(BUZZER_PIN, OUTPUT_PIN);
	DIO_vidSetPinDir(ALARM_LED_PIN, OUTPUT_PIN);
	BUZZER_voidOff();
}

void BUZZER_voidOn(void)
{
	DIO_vidSetPinVal(BUZZER_PIN, HIGH_PIN);
	DIO_vidSetPinVal(ALARM_LED_PIN, HIGH_PIN);
}

void BUZZER_voidOff(void)
{
	DIO_vidSetPinVal(BUZZER_PIN, LOW_PIN);
	DIO_vidSetPinVal(ALARM_LED_PIN, LOW_PIN);
}

void BUZZER_voidToggle(void)
{
	DIO_vidSetPinVal(BUZZER_PIN, TOGGLE_PIN);
	DIO_vidSetPinVal(ALARM_LED_PIN, TOGGLE_PIN);
}
