#include "../SERV/std_types.h"

#include "../MCAL/UART/UART_Init.h"
#include "../HAL/LCD/lcd_Init.h"
#include "../HAL/KEYPAD/keypad_init.h"

#include "Config/app_config.h"
#include "Login_System/LOG_Init.h"
#include "Devices/devices.h"
#include "System/system.h"
#include "Remote/remote.h"
#include "Local/local.h"
#include "UI/ui.h"

static void APP_voidAutoAC(void)
{
	uint8 result = DEV_u8UpdateTemperature();

	if(result & DEV_AC_CHANGED)
	{
		REM_voidNotifyBegin();
		UI_voidPrintP(TXT("[AUTO] Temperature "));
		UI_voidPrintNum(DEV_u8GetTemp());
		UI_voidPrintP(DEV_u8GetAC() ? TXT(" C -> AC is ON") : TXT(" C -> AC is OFF"));
		REM_voidNotifyEnd();
	}
}

int main(void)
{
	uint16 last_temp_read;

	LCD_vid4BitInit();
	Keypad_vidInit();
	USART_voidInitMaster();
	DEV_voidInit();
	SYS_voidInit();

	UI_voidLcdShowP(TXT("   SMART HOME"), TXT("  Starting..."));

	LOG_voidInit();

	DEV_u8UpdateTemperature();
	last_temp_read = SYS_u16Ticks();

	REM_voidInit();
	LOC_voidInit();

	while(1)
	{
		REM_voidTask();
		LOC_voidTask();

		if(SYS_u16Elapsed(last_temp_read) >= CFG_TEMP_PERIOD)
		{
			last_temp_read = SYS_u16Ticks();
			APP_voidAutoAC();
		}
	}

	return 0;
}
