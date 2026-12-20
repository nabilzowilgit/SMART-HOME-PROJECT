#ifndef HAL_LM35_LM35_INIT_H_
#define HAL_LM35_LM35_INIT_H_

#include "../../SERV/std_types.h"

#define LM35_CHANNEL			CH0
#define LM35_VREF_MV			2560UL
#define LM35_ADC_STEPS			1024UL
#define LM35_MV_PER_DEGREE		10UL

void  LM35_voidInit(void);
uint8 LM35_u8ReadTemp(void);
void  LM35_voidStop(void);

#endif
