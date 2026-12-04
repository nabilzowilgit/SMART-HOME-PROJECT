#include "../SERV/std_types.h"
#include "../SERV/bit_math.h"

#include "../MCAL/UART/UART_Init.h"
#include "../MCAL/TIMER/TIMER2/Tim2_Init.h"
#include "../MCAL/EEPROM/EEPROM_init.h"

#include "../HAL/LCD/lcd_Init.h"
#include "../HAL/LM35/LM35_init.h"
#include "../HAL/SERVO/SERVO_init.h"
#include "../HAL/LEDS/LEDS_init.h"
#include "../HAL/DIMMER/DIMMER_Lamp.h"
#include "../HAL/KEYPAD/keypad_init.h"

#include "Login_System/LOG_Init.h"
#include "Login_System/interface.h"

#define F_CPU 16000000UL
#include <util/delay.h>

#define delay(x)	(_delay_ms(x));

uint8 name[9], pass[9];

int main(void)
{
	Keypad_vidInit();
	LCD_vid4BitInit();
	USART_voidInitMaster();

	LOG_voidInit();
	curent_users_count=0;
	if(curent_users_count == NON)
	{
		curent_users_count=1;
		Print_LogInList();
		uint8 user_input = 3, terminal_flag = 3;

		while(1)
		{
			user_input = USART_uint8ReceiveData();
			USART_voidSendData(user_input);
			if((user_input == '1') || (user_input == '2'))
			{
				terminal_flag = 1;
				Keypad_vidOff();
				switch (user_input){
				case '1':
					Print_TerLogin(name,pass);
					if(LOG_u8CheckUser(name,pass)==VALID){
						USART_voidSendStr("VALID");
					}
					else{
						USART_voidSendStr("NOT_VALID");
					}
					break;
				case '2':
					Print_TerLogin(name,pass);
					LOG_u8StoreUser(name,pass);
				}
				break;
			}

			user_input = Keypad_u8CharStat();
			if((user_input == '1') || (user_input == '2'))
			{
				terminal_flag = 0;
				break;
			}
		}

		switch(user_input)
		{
			case 1 :
				break;
			case 2 :
				break;
		}

	}

	while(1)
	{


	}

	return 0;
}
