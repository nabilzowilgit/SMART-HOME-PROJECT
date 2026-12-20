#ifndef F_CPU
#define F_CPU 16000000UL
#endif
#include <util/delay.h>

#include "../../SERV/std_types.h"

#include "../../MCAL/TIMER/TIMER1/Tim1_Init.h"
#include "../../HAL/BUZZER/BUZZER_init.h"

#include "../Config/app_config.h"
#include "../Devices/devices.h"
#include "../UI/ui.h"
#include "system.h"

static volatile uint16 SYS_u16TickCount = 0;
static uint8 SYS_u8Admin   = 0;
static uint8 SYS_u8Keypad  = 1;

static void SYS_voidTick(void)
{
	SYS_u16TickCount++;
}

void SYS_voidInit(void)
{
	TIM1_OVF_FUN = SYS_voidTick;
	TIM1_OVRInterruptEnable();
}

uint16 SYS_u16Ticks(void)
{
	uint16 a, b;

	do
	{
		a = SYS_u16TickCount;
		b = SYS_u16TickCount;
	} while(a != b);

	return a;
}

uint16 SYS_u16Elapsed(uint16 since)
{
	return (uint16)(SYS_u16Ticks() - since);
}

uint8 SYS_u8AdminLogged(void)            { return SYS_u8Admin;  }
void  SYS_voidSetAdminLogged(uint8 l)    { SYS_u8Admin = l;     }
uint8 SYS_u8KeypadAllowed(void)          { return SYS_u8Keypad; }
void  SYS_voidSetKeypadAllowed(uint8 a)  { SYS_u8Keypad = a;    }

void SYS_voidLockdown(void)
{
	DEV_voidAllOff();

	UI_voidNewLine();
	UI_voidPrintLnP(TXT("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!"));
	UI_voidPrintLnP(TXT("  3 WRONG TRIES - SYSTEM LOCKED"));
	UI_voidPrintLnP(TXT("  ALARM IS ON. RESET THE SYSTEM TO UNLOCK"));
	UI_voidPrintLnP(TXT("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!"));

	UI_voidLcdShowP(TXT("!SYSTEM LOCKED!"), TXT("ALARM: RESET MCU"));

	while(1)
	{
		BUZZER_voidToggle();
		_delay_ms(250);
	}
}
