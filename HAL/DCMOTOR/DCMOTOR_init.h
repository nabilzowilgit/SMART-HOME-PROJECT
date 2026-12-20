#ifndef HAL_DCMOTOR_DCMOTOR_INIT_H_
#define HAL_DCMOTOR_DCMOTOR_INIT_H_

#include "../../SERV/std_types.h"
#include "../../MCAL/DIO/dio_init.h"

#define DCMOTOR_PIN		PD3

void DCMOTOR_voidInit(void);
void DCMOTOR_voidOn(void);
void DCMOTOR_voidOff(void);

#endif
