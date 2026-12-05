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
	USART_voidSendStr("WELCOME TO YOUR NEW HOME");
	USART_voidSendData(NL);
	USART_voidSendStr("1. REGISTER");
	USART_voidSendData(NL);
}


void Print_TerLogin(uint8 *name, uint8 *pass){
	USART_voidSendStr("USER NAME: ");
	uint8 i =0;
	while(1){
		name[i]= USART_uint8ReceiveData();
		if(name[i]=='\b'){
			if(i==0){
				name[i]=0;
				continue;
			}
			else{
				USART_voidSendData(name[i]);
				name[i]=0;
				i--;
				name[i]=0;
				continue;
			}
		}
		if(name[i]=='\r'){
			name[i]=0;
			break;
		}
		if(i<8){
			USART_voidSendData(name[i]);
			i++;
		}

	}
	USART_voidSendData(NL);
	USART_voidSendStr("PASSWORD: ");
	i =0;
		while(1){
			name[i]= USART_uint8ReceiveData();
			if(name[i]=='\b'){
				if(i==0){
					name[i]=0;
					continue;
				}
				else{
					USART_voidSendData(name[i]);
					name[i]=0;
					i--;
					name[i]=0;
					continue;
				}
			}
			if(name[i]=='\r'){
				name[1]=0;
				break;
			}
			if(i<8){
				USART_voidSendData('*');
				i++;
			}

		}
}

void Print_KeypadLogin(uint8 *name, uint8 *pass){
	LCD_vid4BitWriteCmd(LCD_CMD_CLEAR_DIS);
	LCD_vid4BitGoto(0,0);
	LCD_vid4BitWriteStr("USER NAME: ");
	LCD_vid4BitGoto(1,0);
	uint8 i =0;
	while(1){
			name[i]= Keypad_u8CharStat();
			if(name[i]=='C'){
				if(i==0){
					name[1]=0;
					continue;
				}
				else{
					name[i]=0;
					i--;
					LCD_vid4BitGoto(1,i);
					LCD_vid4BitWriteChar(' ');
					LCD_vid4BitGoto(1,i);
					name[i]=0;
					continue;
				}
			}
			if(name[i]=='='){
				name[i]=0;
				break;
			}
			if(i<8){
				LCD_vid4BitWriteChar(name[i]);
				i++;
			}

		}
	LCD_vid4BitWriteCmd(LCD_CMD_CLEAR_DIS);
	LCD_vid4BitGoto(0,0);
	LCD_vid4BitWriteStr("PASSWORD: ");
	LCD_vid4BitGoto(1,0);
	i =0;
		while(1){
			name[i]= Keypad_u8CharStat();
			if(name[i]=='C'){
				if(i==0){
					name[i]=0;
					continue;
				}
				else{
					name[i]=0;
					i--;
					LCD_vid4BitGoto(1,i);
					LCD_vid4BitWriteChar(' ');
					LCD_vid4BitGoto(1,i);
					name[i]=0;
					continue;
				}
			}
			if(name[i]=='='){
				name[1]=0;
				break;
			}
			if(i<8){
				LCD_vid4BitWriteChar('*');
				i++;
			}
		}

}

