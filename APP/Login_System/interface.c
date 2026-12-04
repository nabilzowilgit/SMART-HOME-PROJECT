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
	USART_voidSendData(NL);
}


void Print_1thAdminReg(void){
	USART_voidSendStr("WECOME TO YOUR NEW HOME");
	USART_voidSendData(NL);
	LCD_vid4BitGoto(0, 0);
	LCD_vid4BitWriteStr("WECOME TO YOUR NEW HOME");
	LCD_vid4BitGoto(1, 0);


}
void Print_TerLogin(uint8 *name, uint8 *pass)
{
    uint8 i;
    uint8 c;

    /* ===================== USER NAME ===================== */
    USART_voidSendStr((uint8 *)"USER NAME: ");
    i = 0;

    while(1)
    {
        c = USART_uint8ReceiveData();

        if(c == '\r' || c == '\n')
        {
            if(i > 0) break;            /* Enter finishes */
            continue;                   /* ignore empty line / leftover '\n' */
        }

        if(c == '\b' || c == 127)       /* Backspace */
        {
            if(i > 0)
            {
                i--;
                USART_voidSendData('\b');
                USART_voidSendData(' ');
                USART_voidSendData('\b');
            }
            continue;                   /* at i == 0 do nothing */
        }

        if(i < 8)
        {
            name[i++] = c;
            USART_voidSendData(c);      /* show the name */
        }
    }
    while(i < 8) name[i++] = 0;         /* pad with zeros */

    /* ===================== PASSWORD ===================== */
    USART_voidSendStr((uint8 *)"\r\nPASSWORD: ");
    i = 0;

    while(1)
    {
        c = USART_uint8ReceiveData();

        if(c == '\r' || c == '\n')
        {
            if(i > 0) break;
            continue;
        }

        if(c == '\b' || c == 127)
        {
            if(i > 0)
            {
                i--;
                USART_voidSendData('\b');
                USART_voidSendData(' ');
                USART_voidSendData('\b');
            }
            continue;
        }

        if(i < 8)
        {
            pass[i++] = c;
            USART_voidSendData('*');    /* hide the password */
        }
    }
    while(i < 8) pass[i++] = 0;

    USART_voidSendStr((uint8 *)"\r\n");
}

//void Print_TerLogin(uint8 *name, uint8 *pass){
//	USART_voidSendStr("USER NAME: ");
//	for(uint8 i=0 ;i<8;){
//		name[i]= USART_uint8ReceiveData();
//		if(name[i]=='\b'){
//			if(i>0){
//				i--;
//			}
//			continue;
//		}
//		if(name[i]=='\r'){
//			break;
//		}
//		USART_voidSendData(name[i]);
//		i++;
//	}
//	USART_voidSendData(NL);
//	USART_voidSendStr("PASSWORD: ");
//	for(uint8 i=0 ;i<8;i++){
//	pass[i]= USART_uint8ReceiveData();
//	if(pass[i]=='\b'){
//		i -= 2;
//	    USART_voidSendData('\b');
//	    USART_voidSendData(' ');
//	    USART_voidSendData('\b');
//		continue;
//	}
//	if(pass[i]=='\r'){
//		break;
//	}
//	USART_voidSendData(pass[i]);
//	}
//}

