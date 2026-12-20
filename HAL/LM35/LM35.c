#include "../../SERV/std_types.h"
#include "../../SERV/bit_math.h"

#include "../../MCAL/ADC/ADC_init.h"

#include "LM35_init.h"

void LM35_voidInit(void)
{
	ADC_voidInit();
}

uint8 LM35_u8ReadTemp(void)
{
	uint32 adc = ADC_u16ReadBlocking(LM35_CHANNEL);
	uint32 mv  = (adc * LM35_VREF_MV) / LM35_ADC_STEPS;

	return (uint8)(mv / LM35_MV_PER_DEGREE);
}

void LM35_voidStop(void)
{
	ADC_voidSwitchOff();
}
