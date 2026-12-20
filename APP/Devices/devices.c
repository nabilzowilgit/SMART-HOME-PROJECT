#include "../../SERV/std_types.h"

#include "../../HAL/LEDS/LEDS_init.h"
#include "../../HAL/DIMMER/DIMMER_Lamp.h"
#include "../../HAL/SERVO/SERVO_init.h"
#include "../../HAL/DCMOTOR/DCMOTOR_init.h"
#include "../../HAL/BUZZER/BUZZER_init.h"
#include "../../HAL/LM35/LM35_init.h"

#include "../Config/app_config.h"
#include "devices.h"

static uint8 DEV_au8Lamps[DEV_LAMPS_COUNT];
static uint8 DEV_u8Dimmer  = 0;
static uint8 DEV_u8Door    = DEV_DOOR_CLOSED;
static uint8 DEV_u8Temp    = 0;
static uint8 DEV_u8AC      = DEV_OFF;
static uint8 DEV_u8Changed = 1;

void DEV_voidInit(void)
{
	LEDS_voidInitAll();
	DIMlAMP_Init();
	DCMOTOR_voidInit();
	BUZZER_voidInit();
	LM35_voidInit();

	SERVO_Init();
	SERVO_MoveTo(CFG_DOOR_CLOSED_ANGLE);

	for(uint8 i = 0; i < DEV_LAMPS_COUNT; i++)
	{
		DEV_au8Lamps[i] = DEV_OFF;
	}
}

void DEV_voidSetLamp(uint8 lamp, uint8 state)
{
	if((lamp >= 1) && (lamp <= DEV_LAMPS_COUNT))
	{
		state = state ? DEV_ON : DEV_OFF;
		LEDS_voidSwitch(lamp - 1, state ? LED_ON : LED_OFF);
		DEV_au8Lamps[lamp - 1] = state;
		DEV_u8Changed = 1;
	}
}

uint8 DEV_u8GetLamp(uint8 lamp)
{
	if((lamp >= 1) && (lamp <= DEV_LAMPS_COUNT))
	{
		return DEV_au8Lamps[lamp - 1];
	}
	return DEV_OFF;
}

void DEV_voidSetDimmer(uint8 percent)
{
	if(percent > 100) percent = 100;
	DIMLamp_brightness(percent);
	DEV_u8Dimmer  = percent;
	DEV_u8Changed = 1;
}

uint8 DEV_u8GetDimmer(void)
{
	return DEV_u8Dimmer;
}

void DEV_voidSetDoor(uint8 open)
{
	DEV_u8Door = open ? DEV_DOOR_OPEN : DEV_DOOR_CLOSED;
	SERVO_MoveTo(open ? CFG_DOOR_OPEN_ANGLE : CFG_DOOR_CLOSED_ANGLE);
	DEV_u8Changed = 1;
}

uint8 DEV_u8GetDoor(void)
{
	return DEV_u8Door;
}

uint8 DEV_u8UpdateTemperature(void)
{
	uint8 result = 0;
	uint8 temp   = LM35_u8ReadTemp();

	if(temp != DEV_u8Temp)
	{
		DEV_u8Temp = temp;
		result |= DEV_TEMP_CHANGED;
	}

	if((DEV_u8AC == DEV_OFF) && (temp > CFG_AC_ON_TEMP))
	{
		DEV_u8AC = DEV_ON;
		DCMOTOR_voidOn();
		result |= DEV_AC_CHANGED;
	}
	else if((DEV_u8AC == DEV_ON) && (temp < CFG_AC_OFF_TEMP))
	{
		DEV_u8AC = DEV_OFF;
		DCMOTOR_voidOff();
		result |= DEV_AC_CHANGED;
	}

	if(result)
	{
		DEV_u8Changed = 1;
	}

	return result;
}

uint8 DEV_u8GetTemp(void)
{
	return DEV_u8Temp;
}

uint8 DEV_u8GetAC(void)
{
	return DEV_u8AC;
}

uint8 DEV_u8TakeChanged(void)
{
	uint8 changed = DEV_u8Changed;
	DEV_u8Changed = 0;
	return changed;
}

void DEV_voidAllOff(void)
{
	for(uint8 lamp = 1; lamp <= DEV_LAMPS_COUNT; lamp++)
	{
		DEV_voidSetLamp(lamp, DEV_OFF);
	}
	DEV_voidSetDimmer(0);
	DEV_voidSetDoor(0);
	DCMOTOR_voidOff();
	DEV_u8AC = DEV_OFF;
}
