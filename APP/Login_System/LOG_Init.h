#ifndef APP_LOGIN_SYSTEM_LOG_INIT_H_
#define APP_LOGIN_SYSTEM_LOG_INIT_H_

#include "../../SERV/std_types.h"

#define LOG_LETTERS_LIMIT		8
#define LOG_USERS_LIMIT			3
#define LOG_RECORD_SIZE			(2 * LOG_LETTERS_LIMIT)

#define LOG_SIGNATURE_ADDRESS	0x00
#define LOG_SIGNATURE			0xA5
#define LOG_ADMIN_ADDRESS		0x10
#define LOG_REMOTE_ADDRESS		0x20
#define LOG_KEYPAD_ADDRESS		0x60

#define LOG_EMPTY				0xFF

#define LOG_REMOTE				0
#define LOG_KEYPAD				1

#define LOG_NOT_VALID			0
#define LOG_VALID				1
#define LOG_OK					1
#define LOG_FULL				2
#define LOG_EXISTS				3
#define LOG_INVALID				4
#define LOG_NOT_FOUND			5

void  LOG_voidInit(void);

uint8 LOG_u8CheckAdmin(uint8 *user_name, uint8 *password);
uint8 LOG_u8CheckUser (uint8 type, uint8 *user_name, uint8 *password);

uint8 LOG_u8AddUser   (uint8 type, uint8 *user_name, uint8 *password);
uint8 LOG_u8DeleteUser(uint8 type, uint8 *user_name);
void  LOG_voidDeleteAllUsers(uint8 type);

uint8 LOG_u8UsersCount(uint8 type);
uint8 LOG_u8GetUserName(uint8 type, uint8 slot, uint8 *user_name);

#endif
