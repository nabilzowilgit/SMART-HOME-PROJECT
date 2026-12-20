#include "../../SERV/std_types.h"

#include "../../MCAL/EEPROM/EEPROM_init.h"

#include "../Config/app_config.h"
#include "LOG_Init.h"

static uint16 LOG_u16SlotAddress(uint8 type, uint8 slot)
{
	uint16 base = (type == LOG_KEYPAD) ? LOG_KEYPAD_ADDRESS : LOG_REMOTE_ADDRESS;
	return base + ((uint16)slot * LOG_RECORD_SIZE);
}

static void LOG_voidWriteField(uint16 address, uint8 *data)
{
	uint8 end = 0;

	for(uint8 i = 0; i < LOG_LETTERS_LIMIT; i++)
	{
		if(!end && (data[i] == '\0')) end = 1;
		EEPROM_voidStoreChar(address + i, end ? 0 : data[i]);
	}
}

static uint8 LOG_u8FieldEquals(uint16 address, uint8 *data)
{
	uint8 end = 0;

	for(uint8 i = 0; i < LOG_LETTERS_LIMIT; i++)
	{
		if(!end && (data[i] == '\0')) end = 1;
		if(EEPROM_u8ReadChar(address + i) != (end ? 0 : data[i]))
		{
			return 0;
		}
	}

	return (end || (data[LOG_LETTERS_LIMIT] == '\0'));
}

static uint8 LOG_u8SlotUsed(uint8 type, uint8 slot)
{
	uint8 first = EEPROM_u8ReadChar(LOG_u16SlotAddress(type, slot));
	return ((first != LOG_EMPTY) && (first != 0));
}

static uint8 LOG_u8FindUser(uint8 type, uint8 *user_name)
{
	for(uint8 slot = 0; slot < LOG_USERS_LIMIT; slot++)
	{
		if(LOG_u8SlotUsed(type, slot) && LOG_u8FieldEquals(LOG_u16SlotAddress(type, slot), user_name))
		{
			return slot;
		}
	}

	return LOG_USERS_LIMIT;
}

static uint8 LOG_u8Length(uint8 *str)
{
	uint8 len = 0;
	while(str[len] != '\0') len++;
	return len;
}

void LOG_voidInit(void)
{
	if(EEPROM_u8ReadChar(LOG_SIGNATURE_ADDRESS) != LOG_SIGNATURE)
	{
		LOG_voidWriteField(LOG_ADMIN_ADDRESS, (uint8 *)CFG_ADMIN_NAME);
		LOG_voidWriteField(LOG_ADMIN_ADDRESS + LOG_LETTERS_LIMIT, (uint8 *)CFG_ADMIN_PASS);

		LOG_voidDeleteAllUsers(LOG_REMOTE);
		LOG_voidDeleteAllUsers(LOG_KEYPAD);

		EEPROM_voidStoreChar(LOG_SIGNATURE_ADDRESS, LOG_SIGNATURE);
	}
}

uint8 LOG_u8CheckAdmin(uint8 *user_name, uint8 *password)
{
	if(LOG_u8FieldEquals(LOG_ADMIN_ADDRESS, user_name) &&
	   LOG_u8FieldEquals(LOG_ADMIN_ADDRESS + LOG_LETTERS_LIMIT, password))
	{
		return LOG_VALID;
	}

	return LOG_NOT_VALID;
}

uint8 LOG_u8CheckUser(uint8 type, uint8 *user_name, uint8 *password)
{
	uint8 slot = LOG_u8FindUser(type, user_name);

	if((slot != LOG_USERS_LIMIT) &&
	   LOG_u8FieldEquals(LOG_u16SlotAddress(type, slot) + LOG_LETTERS_LIMIT, password))
	{
		return LOG_VALID;
	}

	return LOG_NOT_VALID;
}

uint8 LOG_u8AddUser(uint8 type, uint8 *user_name, uint8 *password)
{
	uint8 name_len = LOG_u8Length(user_name);
	uint8 pass_len = LOG_u8Length(password);

	if((name_len == 0) || (name_len > LOG_LETTERS_LIMIT) ||
	   (pass_len == 0) || (pass_len > LOG_LETTERS_LIMIT) ||
	   (user_name[0] == LOG_EMPTY))
	{
		return LOG_INVALID;
	}

	if((LOG_u8FindUser(type, user_name) != LOG_USERS_LIMIT) ||
	   ((type == LOG_REMOTE) && LOG_u8FieldEquals(LOG_ADMIN_ADDRESS, user_name)))
	{
		return LOG_EXISTS;
	}

	for(uint8 slot = 0; slot < LOG_USERS_LIMIT; slot++)
	{
		if(!LOG_u8SlotUsed(type, slot))
		{
			uint16 address = LOG_u16SlotAddress(type, slot);
			LOG_voidWriteField(address + LOG_LETTERS_LIMIT, password);
			LOG_voidWriteField(address, user_name);
			return LOG_OK;
		}
	}

	return LOG_FULL;
}

uint8 LOG_u8DeleteUser(uint8 type, uint8 *user_name)
{
	uint8 slot = LOG_u8FindUser(type, user_name);

	if(slot == LOG_USERS_LIMIT)
	{
		return LOG_NOT_FOUND;
	}

	uint16 address = LOG_u16SlotAddress(type, slot);
	for(uint8 i = 0; i < LOG_RECORD_SIZE; i++)
	{
		EEPROM_voidStoreChar(address + i, LOG_EMPTY);
	}

	return LOG_OK;
}

void LOG_voidDeleteAllUsers(uint8 type)
{
	for(uint8 slot = 0; slot < LOG_USERS_LIMIT; slot++)
	{
		uint16 address = LOG_u16SlotAddress(type, slot);
		for(uint8 i = 0; i < LOG_RECORD_SIZE; i++)
		{
			EEPROM_voidStoreChar(address + i, LOG_EMPTY);
		}
	}
}

uint8 LOG_u8UsersCount(uint8 type)
{
	uint8 count = 0;

	for(uint8 slot = 0; slot < LOG_USERS_LIMIT; slot++)
	{
		if(LOG_u8SlotUsed(type, slot)) count++;
	}

	return count;
}

uint8 LOG_u8GetUserName(uint8 type, uint8 slot, uint8 *user_name)
{
	user_name[0] = '\0';

	if((slot >= LOG_USERS_LIMIT) || !LOG_u8SlotUsed(type, slot))
	{
		return 0;
	}

	uint16 address = LOG_u16SlotAddress(type, slot);
	for(uint8 i = 0; i < LOG_LETTERS_LIMIT; i++)
	{
		user_name[i] = EEPROM_u8ReadChar(address + i);
	}
	user_name[LOG_LETTERS_LIMIT] = '\0';

	return 1;
}
