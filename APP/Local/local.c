#include "../../SERV/std_types.h"

#include "../../HAL/KEYPAD/keypad_init.h"

#include "../Config/app_config.h"
#include "../Login_System/LOG_Init.h"
#include "../Devices/devices.h"
#include "../System/system.h"
#include "../Remote/remote.h"
#include "../UI/ui.h"
#include "local.h"

#define KEY_ENTER	'='
#define KEY_BACK	'C'

typedef enum
{
	L_IDLE,
	L_WAIT,
	L_LOGIN_NAME,
	L_LOGIN_PASS,
	L_MENU,
	L_LAMP_NUM,
	L_LAMP_ACTION,
	L_DIMMER,
	L_STATUS
} LOC_State;

static LOC_State LOC_enuState  = L_IDLE;
static LOC_State LOC_enuNext   = L_IDLE;
static uint16    LOC_u16WaitStart;
static uint16    LOC_u16LastKey;

static uint8     LOC_u8Logged  = 0;
static uint8     LOC_u8Tries   = 0;
static uint8     LOC_u8Lamp    = 0;

static uint8     LOC_au8Input[LOG_LETTERS_LIMIT + 1];
static uint8     LOC_u8InputLen = 0;
static uint8     LOC_au8Name[LOG_LETTERS_LIMIT + 1];

static void LOC_voidDrawStatus(void)
{
	uint8 line0[17], line1[17];

	UI_voidFormatStatus(line0, line1);
	UI_voidLcdLine(0, line0);
	UI_voidLcdLine(1, line1);
}

static void LOC_voidClearInput(void)
{
	LOC_u8InputLen  = 0;
	LOC_au8Input[0] = '\0';
}

static void LOC_voidEnter(LOC_State state)
{
	LOC_enuState = state;
	LOC_voidClearInput();

	switch(state)
	{
		case L_IDLE:
		case L_STATUS:
			LOC_voidDrawStatus();
			DEV_u8TakeChanged();
			break;

		case L_LOGIN_NAME:
			UI_voidLcdShowP(TXT("Username (=:OK)"), TXT(""));
			UI_voidLcdGoto(1, 0);
			break;

		case L_LOGIN_PASS:
			UI_voidLcdShowP(TXT("Password (=:OK)"), TXT(""));
			UI_voidLcdGoto(1, 0);
			break;

		case L_MENU:
			UI_voidLcdShowP(TXT("1:Lamps 2:Dimmer"), TXT("3:Status 4:Exit"));
			break;

		case L_LAMP_NUM:
			UI_voidLcdShowP(TXT("Lamp no. (1-5)"), TXT("C:Back"));
			break;

		case L_LAMP_ACTION:
			UI_voidLcdLineP(0, TXT("Lamp"));
			UI_voidLcdGoto(0, 5);
			UI_voidLcdChar('0' + LOC_u8Lamp);
			UI_voidLcdGoto(0, 7);
			UI_voidLcdChar('i');
			UI_voidLcdChar('s');
			UI_voidLcdChar(' ');
			UI_voidLcdChar('O');
			if(DEV_u8GetLamp(LOC_u8Lamp)) { UI_voidLcdChar('N'); }
			else                          { UI_voidLcdChar('F'); UI_voidLcdChar('F'); }
			UI_voidLcdLineP(1, TXT("1:ON 2:OFF C:Bk"));
			break;

		case L_DIMMER:
		{
			uint8 num[4];
			uint8 len = UI_u8NumToStr(DEV_u8GetDimmer(), num);

			UI_voidLcdLineP(0, TXT("Dimmer now:"));
			UI_voidLcdGoto(0, 12);
			for(uint8 i = 0; i < len; i++) UI_voidLcdChar(num[i]);
			UI_voidLcdChar('%');
			UI_voidLcdLineP(1, TXT("New %:     =:OK"));
			UI_voidLcdGoto(1, 6);
			break;
		}

		default:
			break;
	}
}

static void LOC_voidWait(LOC_State next)
{
	LOC_enuState     = L_WAIT;
	LOC_enuNext      = next;
	LOC_u16WaitStart = SYS_u16Ticks();
}

static void LOC_voidLogout(void)
{
	LOC_u8Logged = 0;
}

static void LOC_voidNotifyUser(const char *msg)
{
	REM_voidNotifyBegin();
	UI_voidPrintP(TXT("[KEYPAD] user '"));
	UI_voidPrint(LOC_au8Name);
	UI_voidPrintP(TXT("' "));
	UI_voidPrintP(msg);
	REM_voidNotifyEnd();
}

static uint8 LOC_u8TextInput(uint8 key, uint8 masked)
{
	if(key == KEY_ENTER)
	{
		return 1;
	}

	if(key == KEY_BACK)
	{
		if(LOC_u8InputLen > 0)
		{
			LOC_u8InputLen--;
			LOC_au8Input[LOC_u8InputLen] = '\0';
			UI_voidLcdGoto(1, LOC_u8InputLen);
			UI_voidLcdChar(' ');
			UI_voidLcdGoto(1, LOC_u8InputLen);
		}
		else
		{
			LOC_voidEnter(L_IDLE);
		}
		return 0;
	}

	if(((key >= '0') && (key <= '9')) || ((key >= 'a') && (key <= 'z')))
	{
		if(LOC_u8InputLen < LOG_LETTERS_LIMIT)
		{
			UI_voidLcdGoto(1, LOC_u8InputLen);
			UI_voidLcdChar(masked ? '*' : key);
			LOC_au8Input[LOC_u8InputLen++] = key;
			LOC_au8Input[LOC_u8InputLen]   = '\0';
		}
	}

	return 0;
}

static void LOC_voidCheckLogin(void)
{
	if(LOG_u8CheckUser(LOG_KEYPAD, LOC_au8Name, LOC_au8Input) == LOG_VALID)
	{
		LOC_u8Logged = 1;
		LOC_u8Tries  = 0;
		UI_voidLcdLineP(0, TXT("Welcome"));
		UI_voidLcdLine(1, LOC_au8Name);
		LOC_voidNotifyUser(TXT("logged in"));
		LOC_voidWait(L_MENU);
	}
	else
	{
		uint8 num[4];

		LOC_u8Tries++;

		REM_voidNotifyBegin();
		UI_voidPrintP(TXT("[KEYPAD] wrong login, tries left: "));
		UI_voidPrintNum(CFG_MAX_TRIES - LOC_u8Tries);
		REM_voidNotifyEnd();

		if(LOC_u8Tries >= CFG_MAX_TRIES)
		{
			SYS_voidLockdown();
		}

		UI_voidLcdLineP(0, TXT("Wrong user/pass"));
		UI_voidLcdLineP(1, TXT("Tries left:"));
		UI_voidLcdGoto(1, 12);
		UI_u8NumToStr(CFG_MAX_TRIES - LOC_u8Tries, num);
		UI_voidLcdChar(num[0]);
		LOC_voidWait(L_LOGIN_NAME);
	}
}

static void LOC_voidMenuKey(uint8 key)
{
	switch(key)
	{
		case '1': LOC_voidEnter(L_LAMP_NUM); break;
		case '2': LOC_voidEnter(L_DIMMER);   break;
		case '3': LOC_voidEnter(L_STATUS);   break;
		case '4':
			UI_voidLcdLineP(0, TXT("Goodbye"));
			UI_voidLcdLine(1, LOC_au8Name);
			LOC_voidNotifyUser(TXT("logged out"));
			LOC_voidLogout();
			LOC_voidWait(L_IDLE);
			break;
		default: break;
	}
}

static void LOC_voidLampNumKey(uint8 key)
{
	if((key >= '1') && (key <= ('0' + DEV_LAMPS_COUNT)))
	{
		LOC_u8Lamp = key - '0';
		LOC_voidEnter(L_LAMP_ACTION);
	}
	else if(key == KEY_BACK)
	{
		LOC_voidEnter(L_MENU);
	}
}

static void LOC_voidLampActionKey(uint8 key)
{
	if((key == '1') || (key == '2'))
	{
		uint8 on = (key == '1');

		DEV_voidSetLamp(LOC_u8Lamp, on ? DEV_ON : DEV_OFF);

		UI_voidLcdLineP(0, TXT("Lamp"));
		UI_voidLcdGoto(0, 5);
		UI_voidLcdChar('0' + LOC_u8Lamp);
		UI_voidLcdLineP(1, on ? TXT("is now ON") : TXT("is now OFF"));

		REM_voidNotifyBegin();
		UI_voidPrintP(TXT("[KEYPAD] Lamp "));
		UI_voidPrintNum(LOC_u8Lamp);
		UI_voidPrintP(on ? TXT(" is now ON") : TXT(" is now OFF"));
		REM_voidNotifyEnd();

		LOC_voidWait(L_MENU);
	}
	else if(key == KEY_BACK)
	{
		LOC_voidEnter(L_LAMP_NUM);
	}
}

static void LOC_voidDimmerKey(uint8 key)
{
	if((key >= '0') && (key <= '9'))
	{
		if(LOC_u8InputLen < 3)
		{
			UI_voidLcdGoto(1, 6 + LOC_u8InputLen);
			UI_voidLcdChar(key);
			LOC_au8Input[LOC_u8InputLen++] = key;
			LOC_au8Input[LOC_u8InputLen]   = '\0';
		}
	}
	else if(key == KEY_BACK)
	{
		if(LOC_u8InputLen > 0)
		{
			LOC_u8InputLen--;
			LOC_au8Input[LOC_u8InputLen] = '\0';
			UI_voidLcdGoto(1, 6 + LOC_u8InputLen);
			UI_voidLcdChar(' ');
		}
		else
		{
			LOC_voidEnter(L_MENU);
		}
	}
	else if(key == KEY_ENTER)
	{
		uint16 value = UI_u16ParseNum(LOC_au8Input);

		if(value <= 100)
		{
			uint8 num[4];
			uint8 len = UI_u8NumToStr((uint8)value, num);

			DEV_voidSetDimmer((uint8)value);

			UI_voidLcdLineP(0, TXT("Dimmer is now"));
			UI_voidLcdLineP(1, TXT(""));
			UI_voidLcdGoto(1, 0);
			for(uint8 i = 0; i < len; i++) UI_voidLcdChar(num[i]);
			UI_voidLcdChar('%');

			REM_voidNotifyBegin();
			UI_voidPrintP(TXT("[KEYPAD] Dimmer lamp is now "));
			UI_voidPrintNum(value);
			UI_voidPrintP(TXT("%"));
			REM_voidNotifyEnd();

			LOC_voidWait(L_MENU);
		}
		else
		{
			UI_voidLcdShowP(TXT("Invalid value"), TXT("Use 0 to 100"));
			LOC_voidWait(L_DIMMER);
		}
	}
}

void LOC_voidInit(void)
{
	LOC_u16LastKey = SYS_u16Ticks();
	LOC_voidEnter(L_IDLE);
}

void LOC_voidTask(void)
{
	uint8 key = NOTHING_PRESSED;

	if(!SYS_u8KeypadAllowed() && (LOC_enuState != L_IDLE) &&
	   !((LOC_enuState == L_WAIT) && (LOC_enuNext == L_IDLE)))
	{
		if(LOC_u8Logged)
		{
			LOC_voidNotifyUser(TXT("logged out (keypad blocked by admin)"));
			LOC_voidLogout();
		}
		UI_voidLcdShowP(TXT("Keypad blocked"), TXT("by admin"));
		LOC_voidWait(L_IDLE);
		return;
	}

	if((LOC_enuState != L_IDLE) && (LOC_enuState != L_WAIT) &&
	   (SYS_u16Elapsed(LOC_u16LastKey) >= CFG_KEYPAD_TIMEOUT))
	{
		if(LOC_u8Logged)
		{
			LOC_voidNotifyUser(TXT("logged out (no activity)"));
			LOC_voidLogout();
		}
		LOC_voidEnter(L_IDLE);
		return;
	}

	if((LOC_enuState == L_LOGIN_NAME) || (LOC_enuState == L_LOGIN_PASS))
	{
		key = Keypad_u8CharStat();
	}
	else if(LOC_enuState != L_WAIT)
	{
		key = Keypad_u8Stat();
	}

	if(key != NOTHING_PRESSED)
	{
		LOC_u16LastKey = SYS_u16Ticks();
	}

	switch(LOC_enuState)
	{
		case L_IDLE:
			if(key != NOTHING_PRESSED)
			{
				if(SYS_u8KeypadAllowed())
				{
					LOC_voidEnter(L_LOGIN_NAME);
				}
				else
				{
					UI_voidLcdShowP(TXT("Keypad blocked"), TXT("by admin"));
					LOC_voidWait(L_IDLE);
				}
			}
			else if(DEV_u8TakeChanged())
			{
				LOC_voidDrawStatus();
			}
			break;

		case L_WAIT:
			if(SYS_u16Elapsed(LOC_u16WaitStart) >= CFG_LCD_MSG_TIME)
			{
				LOC_voidEnter(LOC_enuNext);
			}
			break;

		case L_LOGIN_NAME:
			if((key != NOTHING_PRESSED) && LOC_u8TextInput(key, 0))
			{
				UI_voidStrCopy(LOC_au8Name, LOC_au8Input, LOG_LETTERS_LIMIT);
				LOC_voidEnter(L_LOGIN_PASS);
			}
			break;

		case L_LOGIN_PASS:
			if((key != NOTHING_PRESSED) && LOC_u8TextInput(key, 1))
			{
				LOC_voidCheckLogin();
			}
			break;

		case L_MENU:        if(key) LOC_voidMenuKey(key);        break;
		case L_LAMP_NUM:    if(key) LOC_voidLampNumKey(key);     break;
		case L_LAMP_ACTION: if(key) LOC_voidLampActionKey(key);  break;
		case L_DIMMER:      if(key) LOC_voidDimmerKey(key);      break;

		case L_STATUS:
			if(key != NOTHING_PRESSED)
			{
				LOC_voidEnter(L_MENU);
			}
			else if(DEV_u8TakeChanged())
			{
				LOC_voidDrawStatus();
			}
			break;

		default:
			LOC_voidEnter(L_IDLE);
			break;
	}
}
