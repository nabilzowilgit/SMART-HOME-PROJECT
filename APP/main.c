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
uint8 loged_user =0, loged_admin=0;
uint8 login_tries =3;

int main(void)
{
	Keypad_vidInit();
	LCD_vid4BitInit();
	USART_voidInitMaster();

	LOG_voidInit();
	uint8 user_input = 0;
	if(curent_users_count == NON){
		Print_1thAdminReg();
		while(1){
			user_input = USART_uint8ReceiveData();
			switch (user_input){
				case '1':
					USART_voidSendData('\f');
					Print_TerLogin(name,pass);
					LOG_voidStoreAdmin(name,pass);
					break;
				default:
					USART_voidSendStr("wrong number");
					USART_voidSendData('\r');
					continue;
			}
			break;
		}
	}

	while(1){
		while(1){
			Keypad_vidOn();
			USART_voidOn();
			Print_LogInList();
			user_input =0;
			user_input = USART_uint8ReceiveData();
			if(user_input){
				Keypad_vidOff();
				switch (user_input){
					case '1':
						USART_voidSendData('\f');
						Print_TerLogin(name,pass);
						if(LOG_u8CheckUser(name,pass)==VALID){
							loged_user=1;
						}
						else if(LOG_u8CheckAdmin(name,pass)){
							loged_admin=1;
						}
						else{
							USART_voidSendStr("WRONG user name or password");
							USART_voidSendData('\r');
							USART_voidSendStr("remaining tries: ");
							login_tries--;
							USART_voidSendData(login_tries);
							USART_voidSendData('\r');
							USART_voidSendData('\r');
							continue;
						}
						break;
					case '2':
						if(curent_users_count<USERS_LIMIT){
							USART_voidSendData('\f');
							Print_TerLogin(name,pass);
							LOG_u8StoreUser(name,pass);
						}
						else{
							USART_voidSendStr("USERS LIMIT REACHED");
							continue;
						}
						break;
					default:
						USART_voidSendStr("wrong number");
						USART_voidSendData('\r');
						USART_voidSendData('\r');
						continue;
				}
				break;
			}
			user_input = Keypad_u8Stat();
			if(user_input){
				USART_voidOff();
				switch (user_input){
					case '1':
						USART_voidSendData('\f');
						Print_TerLogin(name,pass);
						if(LOG_u8CheckUser(name,pass)==VALID){
							loged_user=1;
						}
						else if(LOG_u8CheckAdmin(name,pass)){
							loged_admin=1;
						}
						else{
							USART_voidSendStr("WRONG user name or password");
							USART_voidSendData('\r');
							USART_voidSendStr("remaining tries: ");
							login_tries--;
							USART_voidSendData(login_tries);
							USART_voidSendData('\r');
							USART_voidSendData('\r');
							continue;
						}
							break;
					case '2':
						USART_voidSendData('\f');
						Print_TerLogin(name,pass);
						LOG_u8StoreUser(name,pass);
						break;
					default:
						USART_voidSendStr("wrong number");
						USART_voidSendData('\r');
						continue;
				}
				break;
			}
		}
	}

	return 0;
}
