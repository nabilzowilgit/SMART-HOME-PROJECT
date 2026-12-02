#include "../../SERV/std_types.h"

#include "LOG_Init.h"
#include "../../MCAL/EEPROM/EEPROM_init.h"

void LOG_voidInit()
{
	uint8 admin_user_name[LETTERS_LIMIT] = "admin";
	uint8 admin_password[LETTERS_LIMIT] = "1234567";

	LOG_voidStoreAdmin(admin_user_name, admin_password);

	curent_users_count = EEPROM_u8ReadChar(CURRENT_USERS_COUNT_ADDRESS);

	if(curent_users_count == EMPTY)
	{
		curent_users_count = 0; //THERE WAS NO USERS
		EEPROM_voidStoreChar(CURRENT_USERS_COUNT_ADDRESS, curent_users_count);
	}

	empty_user_address = USERS_START_ADDRESS; /* default if all are empty */

	for(uint8 slot = 0; slot < USERS_LIMIT; slot++)
	{
		if(EEPROM_u8ReadChar(USER_ADDRESS(slot)) == EMPTY)
		{
			empty_user_address = USER_ADDRESS(slot);
			break;
		}
	}
}

static void LOG_voidWriteField(uint8 address, uint8 *data)
{
	for(uint8 i = 0; i < LETTERS_LIMIT; i++)
	{
		EEPROM_voidStoreChar(address + i, data[i]);
	}
}

uint8 LOG_u8StoreUser(uint8 *user_name, uint8 *password)
{
	// WE CAN PREVENT REPETITION LATER
	if(curent_users_count < USERS_LIMIT) // USERS NOT FULL STILL
	{
		LOG_voidWriteField(empty_user_address, user_name);
		LOG_voidWriteField(empty_user_address + LETTERS_LIMIT, password);
		EEPROM_voidStoreChar(CURRENT_USERS_COUNT_ADDRESS, ++curent_users_count);

		/* FIND THE NEXT EMPTY SLOT FOR THE NEXT USER */
		for(uint8 slot = 0; slot < USERS_LIMIT; slot++)
		{
			if(EEPROM_u8ReadChar(USER_ADDRESS(slot)) == EMPTY)
			{
				empty_user_address = USER_ADDRESS(slot);
				break;
			}
		}
		/* if no slot was found, the count is now 3, so the if above blocks storing */

		return VALID;
	}

	return NOT_VALID; // FULL
}

uint8 LOG_u8CheckUser (uint8 *user_name, uint8 *password)
{
	if(curent_users_count) //CHECKING IF THERE ARE USERS OR NOT
	{
		uint8 letters;

		for(uint8 users = 0; users < USERS_LIMIT; users++) // CHECKING ON THE 3 USERS
		{
			for(letters = 0; letters < LETTERS_LIMIT; letters++)	//CHECKING ON THE USER NAMES AND PASSWORDS OF THE USERS
			{
				if((user_name[letters] != EEPROM_u8ReadChar(USERS_START_ADDRESS + (users * USER_RECORD_SIZE) + letters))
				|| (password [letters] != EEPROM_u8ReadChar(USERS_START_ADDRESS + (users * USER_RECORD_SIZE) + LETTERS_LIMIT + letters)))
				{
					break; //LETTERS STOP INCEASING
				}
			}

			if (letters == LETTERS_LIMIT)
			{
				return VALID;   /* every letter matched */
			}
		}
	}

	return NOT_VALID;
}

void LOG_voidStoreAdmin(uint8 *user_name, uint8 *password)
{
	LOG_voidWriteField(ADMIN_START_ADDRESS, user_name);
	LOG_voidWriteField(ADMIN_START_ADDRESS + LETTERS_LIMIT, password);
}

uint8 LOG_u8CheckAdmin (uint8 *user_name, uint8 *password)
{
	for(uint8 letters = 0; letters < LETTERS_LIMIT; letters++)	//CHECKING ON THE USER NAMES AND PASSWORDS OF THE USERS
	{
		if((user_name[letters] != EEPROM_u8ReadChar(ADMIN_START_ADDRESS + letters))
		|| (password [letters] != EEPROM_u8ReadChar(ADMIN_START_ADDRESS + LETTERS_LIMIT + letters)))
		{
			return NOT_VALID; // WRONG USER NAME OR PASSWORD
		}
	}

	return VALID;
}

/* returns the slot (0, 1, 2) of the matching user, or USERS_LIMIT if not found */
static uint8 LOG_u8FindUser(uint8 *user_name, uint8 *password)
{
	uint8 letters;

	for(uint8 slot = 0; slot < USERS_LIMIT; slot++)
	{
		for(letters = 0; letters < LETTERS_LIMIT; letters++)
		{
			if((user_name[letters] != EEPROM_u8ReadChar(USER_ADDRESS(slot) + letters))
			|| (password [letters] != EEPROM_u8ReadChar(USER_ADDRESS(slot) + LETTERS_LIMIT + letters)))
			{
				break;
			}
		}

		if(letters == LETTERS_LIMIT)
		{
			return slot;
		}
	}

	return USERS_LIMIT; /* NOT FOUND */
}

uint8 LOG_u8DeleteUser(uint8 *user_name, uint8 *password)
{
	uint8 slot = LOG_u8FindUser(user_name, password);

	if(slot != USERS_LIMIT) /* USER FOUND */
	{
		for(uint8 i = 0; i < USER_RECORD_SIZE; i++) /* CLEAR USERNAME + PASSWORD */
		{
			EEPROM_voidStoreChar(USER_ADDRESS(slot) + i, EMPTY);
		}

		EEPROM_voidStoreChar(CURRENT_USERS_COUNT_ADDRESS, --curent_users_count);

		empty_user_address = USER_ADDRESS(slot); /* NEXT USER REUSES THIS SLOT */

		return VALID;
	}

	return NOT_VALID; /* USER NOT FOUND */
}

void LOG_voidDeleteAllUsers(void)
{
	/* CLEAR ALL USER SLOTS: 3 USERS x 16 BYTES = 0x10 TO 0x3F */
	for(uint8 i = 0; i < (USERS_LIMIT * USER_RECORD_SIZE); i++)
	{
		EEPROM_voidStoreChar(USERS_START_ADDRESS + i, EMPTY);
	}

	/* RESET THE COUNT */
	curent_users_count = 0;
	EEPROM_voidStoreChar(CURRENT_USERS_COUNT_ADDRESS, curent_users_count);

	/* NEXT USER GOES TO THE FIRST SLOT */
	empty_user_address = USERS_START_ADDRESS;
}

//uint8 LOG_StoreData(uint8 *name, uint8 *pass){
//	uint8 block=0;
//	for (block=0; block<64; block++){
//		if (EEPROM_u8ReadChar(block*16)==0xFF){
//			uint16 add=block*16;
//			for(uint8 i=0;name[i] != '\0';i++){
//				EEPROM_voidStoreChar(add,name[i]);
//				add++;
//			}
//			for(uint8 i=0;pass[i] != '\0';i++){
//				EEPROM_voidStoreChar(add,pass[i]);
//				add++;
//			}
//		}
//	}
//	return block;
//}
//
//void LOG_MoveData(uint8 from, uint8 to){
//	for(uint8 i=0;i<16;i++){
//		EEPROM_voidStoreChar((to*16)+i,EEPROM_u8ReadChar((from*16)+i));
//	}
//}
//
//uint8 LOG_BlockNum(uint8 start){
//	uint8 num=0;
//	while (EEPROM_u8ReadChar(start*16)!=0xFF){
//		num++;
//		start++;
//	}
//	return num;
//}
//
//void LOG_DELdata(uint8 *name, uint8 *pass){
//	uint16 add=LOG_CheckData(name,pass);
//
//	if(add==0){
//		return;
//	}
//	else {
//		uint8 num=LOG_BlockNum(add-1);
//		add=(add-1);
//		num+=add;
//		for(uint8 i=add;i<num;i++){
//			LOG_MoveData(i+1,i);
//		}
//		num*=16;
//			for(uint16 i=num;num<(i+16);num++){
//				EEPROM_voidStoreChar(num,0xFF);
//			}
//	}
//
//
//}
//
//uint8 LOG_CheckData(uint8 *name, uint8 *pass){
//	uint8 data[16];
//	for (uint8 i=0;i<8;i++){
//		data[i]=name[i];
//	}
//	for (uint8 i=0;i<8;i++){
//		data[i+8]=pass[i];
//	}
//	uint8 count=0,block=0;
//	uint16 add=0;
//	while(EEPROM_u8ReadChar(add)!=0xFF && block < 64){
//		for (uint8 i=0;i<16;i++){
//			if (EEPROM_u8ReadChar(add)==data[i]){
//				count++;
//				add++;
//			}
//			else{
//				add-=count;
//				count=0;
//				add+=16;
//				block++;
//				break;
//			}
//		}
//		if(count==16){
//			return (block + 1);
//		}
//	}
//	return NON;
//}
//
