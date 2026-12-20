#include "../../SERV/std_types.h"
#include "../../MCAL/DIO/dio_init.h"

#include "DCMOTOR_init.h"

void DCMOTOR_voidInit(void)
{
	DIO_vidSetPinDir(DCMOTOR_PIN, OUTPUT_PIN);
	DIO_vidSetPinVal(DCMOTOR_PIN, LOW_PIN);
}

void DCMOTOR_voidOn(void)
{
	DIO_vidSetPinVal(DCMOTOR_PIN, HIGH_PIN);
}

void DCMOTOR_voidOff(void)
{
	DIO_vidSetPinVal(DCMOTOR_PIN, LOW_PIN);
}
