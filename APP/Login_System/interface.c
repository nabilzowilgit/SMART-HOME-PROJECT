#include "../../SERV/std_types.h"
#include "../../SERV/bit_math.h"


#include "../../HAL/LCD/lcd_Init.h"
#include "../../MCAL/UART/UART_Init.h"

#include "interface.h"

void Print_LogInList(void)
{
	LCD_vid4BitGoto(0, 0);
	LCD_vid4BitWriteStr(LOG_IN);
	USART_voidSendStr(LOG_IN);

	USART_voidSendData(NL);

	LCD_vid4BitGoto(1, 0);
	LCD_vid4BitWriteStr(REGISTER);
	USART_voidSendStr(REGISTER);
}
