#include "../../SERV/std_types.h"

#include "../../MCAL/UART/UART_Init.h"

#include "../Config/app_config.h"
#include "../Login_System/LOG_Init.h"
#include "../Devices/devices.h"
#include "../System/system.h"
#include "../UI/ui.h"
#include "remote.h"

typedef enum
{
	R_LOGIN_NAME,
	R_LOGIN_PASS,
	R_MENU,
	R_LAMP_NUM,
	R_LAMP_ACTION,
	R_DIMMER,
	R_DOOR,
	R_ADD_TYPE,
	R_ADD_NAME,
	R_ADD_PASS,
	R_DEL_TYPE,
	R_DEL_NAME
} REM_State;

#define ROLE_NONE		0
#define ROLE_ADMIN		1
#define ROLE_USER		2

typedef enum
{
	ACT_NONE,
	ACT_LAMPS,
	ACT_DIMMER,
	ACT_DOOR,
	ACT_STATUS,
	ACT_ADD,
	ACT_REMOVE,
	ACT_LIST,
	ACT_KEYPAD,
	ACT_LOGOUT
} REM_Action;

#define REM_INPUT_MAX	LOG_LETTERS_LIMIT

static REM_State   REM_enuState = R_LOGIN_NAME;
static uint8       REM_u8Role   = ROLE_NONE;
static uint8       REM_u8Tries  = 0;

static uint8       REM_au8Input[REM_INPUT_MAX + 1];
static uint8       REM_u8InputLen = 0;
static uint8       REM_u8Masked   = 0;
static const char *REM_pcPrompt   = NULL;
static uint8       REM_u8LastChar = 0;

static uint8       REM_au8Name[LOG_LETTERS_LIMIT + 1];
static uint8       REM_au8NewName[LOG_LETTERS_LIMIT + 1];
static uint8       REM_u8Lamp     = 0;
static uint8       REM_u8UserType = LOG_REMOTE;

static void REM_voidPrompt(REM_State next, const char *prompt, uint8 masked)
{
	REM_enuState   = next;
	REM_pcPrompt   = prompt;
	REM_u8Masked   = masked;
	REM_u8InputLen = 0;
	REM_au8Input[0] = '\0';
	UI_voidPrintP(prompt);
}

static void REM_voidGoLogin(void)
{
	REM_u8Role = ROLE_NONE;
	UI_voidNewLine();
	REM_voidPrompt(R_LOGIN_NAME, TXT("Hey, please enter your username: "), 0);
}

static void REM_voidPrintOnOff(uint8 on)
{
	UI_voidPrintP(on ? TXT("ON") : TXT("OFF"));
}

static void REM_voidShowMenu(void)
{
	UI_voidNewLine();
	if(REM_u8Role == ROLE_ADMIN)
	{
		UI_voidPrintP(TXT("------------ ADMIN MENU ------------"));
	}
	else
	{
		UI_voidPrintP(TXT("------------ USER MENU -------------"));
	}
	UI_voidNewLine();

	UI_voidPrintP(TXT("Temp: "));
	UI_voidPrintNum(DEV_u8GetTemp());
	UI_voidPrintP(TXT(" C  |  AC: "));
	REM_voidPrintOnOff(DEV_u8GetAC());
	UI_voidNewLine();

	if(REM_u8Role == ROLE_ADMIN)
	{
		UI_voidPrintLnP(TXT("1. Lamps (1-5)"));
		UI_voidPrintLnP(TXT("2. Dimmer lamp"));
		UI_voidPrintLnP(TXT("3. Door"));
		UI_voidPrintLnP(TXT("4. Show status"));
		UI_voidPrintLnP(TXT("5. Add user"));
		UI_voidPrintLnP(TXT("6. Remove user"));
		UI_voidPrintLnP(TXT("7. List users"));
		UI_voidPrintP  (TXT("8. Keypad/LCD: "));
		UI_voidPrintP(SYS_u8KeypadAllowed() ? TXT("ALLOWED (press 8 to block)") : TXT("BLOCKED (press 8 to allow)"));
		UI_voidNewLine();
		UI_voidPrintLnP(TXT("9. Logout"));
	}
	else
	{
		UI_voidPrintLnP(TXT("1. Lamps (1-5)"));
		UI_voidPrintLnP(TXT("2. Dimmer lamp"));
		UI_voidPrintLnP(TXT("3. Show status"));
		UI_voidPrintLnP(TXT("4. Logout"));
	}

	REM_voidPrompt(R_MENU, TXT("Choice: "), 0);
}

static void REM_voidShowStatus(void)
{
	UI_voidNewLine();
	UI_voidPrintLnP(TXT("------------- STATUS ---------------"));
	for(uint8 lamp = 1; lamp <= DEV_LAMPS_COUNT; lamp++)
	{
		UI_voidPrintP(TXT("Lamp "));
		UI_voidPrintNum(lamp);
		UI_voidPrintP(TXT("  : "));
		REM_voidPrintOnOff(DEV_u8GetLamp(lamp));
		UI_voidNewLine();
	}
	UI_voidPrintP(TXT("Dimmer  : "));
	UI_voidPrintNum(DEV_u8GetDimmer());
	UI_voidPrintLnP(TXT("%"));
	UI_voidPrintP(TXT("Door    : "));
	UI_voidPrintLnP(DEV_u8GetDoor() ? TXT("OPEN") : TXT("CLOSED"));
	UI_voidPrintP(TXT("Temp    : "));
	UI_voidPrintNum(DEV_u8GetTemp());
	UI_voidPrintLnP(TXT(" C"));
	UI_voidPrintP(TXT("AC      : "));
	REM_voidPrintOnOff(DEV_u8GetAC());
	UI_voidPrintLnP(TXT("  (auto: ON above 28 C, OFF below 21 C)"));
	UI_voidPrintP(TXT("Keypad  : "));
	UI_voidPrintLnP(SYS_u8KeypadAllowed() ? TXT("ALLOWED") : TXT("BLOCKED by admin"));
}

static void REM_voidListUsers(void)
{
	uint8 name[LOG_LETTERS_LIMIT + 1];

	for(uint8 type = LOG_REMOTE; type <= LOG_KEYPAD; type++)
	{
		uint8 first = 1;

		UI_voidPrintP((type == LOG_REMOTE) ? TXT("Remote users (") : TXT("Keypad users ("));
		UI_voidPrintNum(LOG_u8UsersCount(type));
		UI_voidPrintP(TXT("/"));
		UI_voidPrintNum(LOG_USERS_LIMIT);
		UI_voidPrintP(TXT("): "));

		for(uint8 slot = 0; slot < LOG_USERS_LIMIT; slot++)
		{
			if(LOG_u8GetUserName(type, slot, name))
			{
				if(!first) UI_voidPrintP(TXT(", "));
				UI_voidPrint(name);
				first = 0;
			}
		}
		if(first) UI_voidPrintP(TXT("(none)"));
		UI_voidNewLine();
	}
}

static REM_Action REM_enuGetAction(uint8 choice)
{
	if(REM_u8Role == ROLE_ADMIN)
	{
		switch(choice)
		{
			case 1: return ACT_LAMPS;
			case 2: return ACT_DIMMER;
			case 3: return ACT_DOOR;
			case 4: return ACT_STATUS;
			case 5: return ACT_ADD;
			case 6: return ACT_REMOVE;
			case 7: return ACT_LIST;
			case 8: return ACT_KEYPAD;
			case 9: return ACT_LOGOUT;
			default: return ACT_NONE;
		}
	}
	else
	{
		switch(choice)
		{
			case 1: return ACT_LAMPS;
			case 2: return ACT_DIMMER;
			case 3: return ACT_STATUS;
			case 4: return ACT_LOGOUT;
			default: return ACT_NONE;
		}
	}
}

static uint8 REM_u8KeypadText(const uint8 *str)
{
	for(uint8 i = 0; str[i] != '\0'; i++)
	{
		if(!(((str[i] >= '0') && (str[i] <= '9')) || ((str[i] >= 'a') && (str[i] <= 'z'))))
		{
			return 0;
		}
	}
	return 1;
}

static void REM_voidHandleLogin(void)
{
	if(LOG_u8CheckAdmin(REM_au8Name, REM_au8Input) == LOG_VALID)
	{
		REM_u8Role  = ROLE_ADMIN;
		REM_u8Tries = 0;
		SYS_voidSetAdminLogged(1);
		SYS_voidSetKeypadAllowed(0);
		UI_voidNewLine();
		UI_voidPrintP(TXT("Welcome "));
		UI_voidPrint(REM_au8Name);
		UI_voidPrintLnP(TXT("! (ADMIN)"));
		UI_voidPrintLnP(TXT("Keypad/LCD is BLOCKED while you are logged in (option 8 allows it)."));
		REM_voidShowMenu();
	}
	else if(LOG_u8CheckUser(LOG_REMOTE, REM_au8Name, REM_au8Input) == LOG_VALID)
	{
		REM_u8Role  = ROLE_USER;
		REM_u8Tries = 0;
		UI_voidNewLine();
		UI_voidPrintP(TXT("Welcome "));
		UI_voidPrint(REM_au8Name);
		UI_voidPrintLnP(TXT("!"));
		REM_voidShowMenu();
	}
	else
	{
		REM_u8Tries++;
		if(REM_u8Tries >= CFG_MAX_TRIES)
		{
			SYS_voidLockdown();
		}
		UI_voidPrintP(TXT("Wrong username or password. Tries left: "));
		UI_voidPrintNum(CFG_MAX_TRIES - REM_u8Tries);
		UI_voidNewLine();
		REM_voidGoLogin();
	}
}

static void REM_voidHandleMenu(void)
{
	uint16 choice = UI_u16ParseNum(REM_au8Input);
	REM_Action action = (choice <= 9) ? REM_enuGetAction((uint8)choice) : ACT_NONE;

	switch(action)
	{
		case ACT_LAMPS:
			REM_voidPrompt(R_LAMP_NUM, TXT("Enter lamp number (1-5), 0 = back: "), 0);
			break;

		case ACT_DIMMER:
			UI_voidPrintP(TXT("Dimmer lamp is now "));
			UI_voidPrintNum(DEV_u8GetDimmer());
			UI_voidPrintLnP(TXT("%"));
			REM_voidPrompt(R_DIMMER, TXT("Enter brightness (0-100), empty = back: "), 0);
			break;

		case ACT_DOOR:
			UI_voidPrintP(TXT("Door is "));
			UI_voidPrintLnP(DEV_u8GetDoor() ? TXT("OPEN") : TXT("CLOSED"));
			REM_voidPrompt(R_DOOR, TXT("1. Open  2. Close  0. Back: "), 0);
			break;

		case ACT_STATUS:
			REM_voidShowStatus();
			REM_voidShowMenu();
			break;

		case ACT_ADD:
			REM_voidPrompt(R_ADD_TYPE, TXT("User type: 1. Remote (terminal)  2. Keypad (LCD)  0. Back: "), 0);
			break;

		case ACT_REMOVE:
			REM_voidPrompt(R_DEL_TYPE, TXT("User type: 1. Remote (terminal)  2. Keypad (LCD)  0. Back: "), 0);
			break;

		case ACT_LIST:
			UI_voidNewLine();
			REM_voidListUsers();
			REM_voidShowMenu();
			break;

		case ACT_KEYPAD:
			SYS_voidSetKeypadAllowed(!SYS_u8KeypadAllowed());
			UI_voidPrintP(TXT("Keypad/LCD is now "));
			UI_voidPrintLnP(SYS_u8KeypadAllowed() ? TXT("ALLOWED") : TXT("BLOCKED"));
			REM_voidShowMenu();
			break;

		case ACT_LOGOUT:
			UI_voidPrintP(TXT("Goodbye "));
			UI_voidPrint(REM_au8Name);
			UI_voidPrintLnP(TXT("."));
			if(REM_u8Role == ROLE_ADMIN)
			{
				SYS_voidSetAdminLogged(0);
				SYS_voidSetKeypadAllowed(1);
			}
			REM_voidGoLogin();
			break;

		default:
			UI_voidPrintLnP(TXT("Invalid choice."));
			REM_voidPrompt(R_MENU, TXT("Choice: "), 0);
			break;
	}
}

static void REM_voidHandleLampNum(void)
{
	uint16 lamp = UI_u16ParseNum(REM_au8Input);

	if(lamp == 0)
	{
		REM_voidShowMenu();
	}
	else if((lamp >= 1) && (lamp <= DEV_LAMPS_COUNT))
	{
		REM_u8Lamp = (uint8)lamp;
		UI_voidPrintP(TXT("Lamp "));
		UI_voidPrintNum(REM_u8Lamp);
		UI_voidPrintP(TXT(" is "));
		REM_voidPrintOnOff(DEV_u8GetLamp(REM_u8Lamp));
		UI_voidNewLine();
		REM_voidPrompt(R_LAMP_ACTION, TXT("1. ON  2. OFF  0. Back: "), 0);
	}
	else
	{
		UI_voidPrintLnP(TXT("Invalid lamp number."));
		REM_voidPrompt(R_LAMP_NUM, TXT("Enter lamp number (1-5), 0 = back: "), 0);
	}
}

static void REM_voidHandleLampAction(void)
{
	uint16 choice = UI_u16ParseNum(REM_au8Input);

	if((choice == 1) || (choice == 2))
	{
		DEV_voidSetLamp(REM_u8Lamp, (choice == 1) ? DEV_ON : DEV_OFF);
		UI_voidPrintP(TXT("Lamp "));
		UI_voidPrintNum(REM_u8Lamp);
		UI_voidPrintP(TXT(" is now "));
		REM_voidPrintOnOff(DEV_u8GetLamp(REM_u8Lamp));
		UI_voidNewLine();
		REM_voidShowMenu();
	}
	else if(choice == 0)
	{
		REM_voidShowMenu();
	}
	else
	{
		UI_voidPrintLnP(TXT("Invalid choice."));
		REM_voidPrompt(R_LAMP_ACTION, TXT("1. ON  2. OFF  0. Back: "), 0);
	}
}

static void REM_voidHandleDimmer(void)
{
	uint16 value;

	if(REM_u8InputLen == 0)
	{
		REM_voidShowMenu();
		return;
	}

	value = UI_u16ParseNum(REM_au8Input);
	if(value <= 100)
	{
		DEV_voidSetDimmer((uint8)value);
		UI_voidPrintP(TXT("Dimmer lamp is now "));
		UI_voidPrintNum(DEV_u8GetDimmer());
		UI_voidPrintLnP(TXT("%"));
		REM_voidShowMenu();
	}
	else
	{
		UI_voidPrintLnP(TXT("Invalid value, use 0 to 100."));
		REM_voidPrompt(R_DIMMER, TXT("Enter brightness (0-100), empty = back: "), 0);
	}
}

static void REM_voidHandleDoor(void)
{
	uint16 choice = UI_u16ParseNum(REM_au8Input);

	if((choice == 1) || (choice == 2))
	{
		DEV_voidSetDoor(choice == 1);
		UI_voidPrintP(TXT("Door is now "));
		UI_voidPrintLnP(DEV_u8GetDoor() ? TXT("OPEN") : TXT("CLOSED"));
		REM_voidShowMenu();
	}
	else if(choice == 0)
	{
		REM_voidShowMenu();
	}
	else
	{
		UI_voidPrintLnP(TXT("Invalid choice."));
		REM_voidPrompt(R_DOOR, TXT("1. Open  2. Close  0. Back: "), 0);
	}
}

static uint8 REM_u8HandleType(void)
{
	uint16 choice = UI_u16ParseNum(REM_au8Input);

	if(choice == 1)      { REM_u8UserType = LOG_REMOTE; return 1; }
	else if(choice == 2) { REM_u8UserType = LOG_KEYPAD; return 1; }
	else if(choice == 0) { REM_voidShowMenu(); return 0; }

	UI_voidPrintLnP(TXT("Invalid choice."));
	REM_voidPrompt(REM_enuState, REM_pcPrompt, 0);
	return 0;
}

static void REM_voidHandleAddPass(void)
{
	uint8 result;

	if((REM_u8UserType == LOG_KEYPAD) &&
	   (!REM_u8KeypadText(REM_au8NewName) || !REM_u8KeypadText(REM_au8Input)))
	{
		UI_voidPrintLnP(TXT("Keypad users can use only digits and small letters (a-z)."));
		REM_voidShowMenu();
		return;
	}

	result = LOG_u8AddUser(REM_u8UserType, REM_au8NewName, REM_au8Input);
	switch(result)
	{
		case LOG_OK:
			UI_voidPrintP((REM_u8UserType == LOG_REMOTE) ? TXT("Remote user '") : TXT("Keypad user '"));
			UI_voidPrint(REM_au8NewName);
			UI_voidPrintLnP(TXT("' added."));
			break;
		case LOG_FULL:
			UI_voidPrintLnP(TXT("Users list is full (3 users max). Remove a user first."));
			break;
		case LOG_EXISTS:
			UI_voidPrintLnP(TXT("This username already exists."));
			break;
		default:
			UI_voidPrintLnP(TXT("Username and password must be 1 to 8 characters."));
			break;
	}
	REM_voidShowMenu();
}

static void REM_voidHandleDelName(void)
{
	if(LOG_u8DeleteUser(REM_u8UserType, REM_au8Input) == LOG_OK)
	{
		UI_voidPrintP(TXT("User '"));
		UI_voidPrint(REM_au8Input);
		UI_voidPrintLnP(TXT("' removed."));
	}
	else
	{
		UI_voidPrintLnP(TXT("User not found."));
	}
	REM_voidShowMenu();
}

static void REM_voidHandleLine(void)
{
	switch(REM_enuState)
	{
		case R_LOGIN_NAME:
			UI_voidStrCopy(REM_au8Name, REM_au8Input, LOG_LETTERS_LIMIT);
			REM_voidPrompt(R_LOGIN_PASS, TXT("Please enter your password: "), 1);
			break;

		case R_LOGIN_PASS:   REM_voidHandleLogin();       break;
		case R_MENU:         REM_voidHandleMenu();        break;
		case R_LAMP_NUM:     REM_voidHandleLampNum();     break;
		case R_LAMP_ACTION:  REM_voidHandleLampAction();  break;
		case R_DIMMER:       REM_voidHandleDimmer();      break;
		case R_DOOR:         REM_voidHandleDoor();        break;

		case R_ADD_TYPE:
			if(REM_u8HandleType())
			{
				REM_voidPrompt(R_ADD_NAME, TXT("New username (max 8 characters): "), 0);
			}
			break;

		case R_ADD_NAME:
			UI_voidStrCopy(REM_au8NewName, REM_au8Input, LOG_LETTERS_LIMIT);
			REM_voidPrompt(R_ADD_PASS, TXT("New password (max 8 characters): "), 1);
			break;

		case R_ADD_PASS:     REM_voidHandleAddPass();     break;

		case R_DEL_TYPE:
			if(REM_u8HandleType())
			{
				REM_voidPrompt(R_DEL_NAME, TXT("Username to remove: "), 0);
			}
			break;

		case R_DEL_NAME:     REM_voidHandleDelName();     break;

		default:
			REM_voidGoLogin();
			break;
	}
}

void REM_voidInit(void)
{
	UI_voidNewLine();
	UI_voidPrintLnP(TXT("===================================="));
	UI_voidPrintLnP(TXT("        SMART HOME SYSTEM"));
	UI_voidPrintLnP(TXT("===================================="));
	REM_voidGoLogin();
}

void REM_voidTask(void)
{
	uint8 c;

	while(USART_u8ReceiveNoBlock(&c))
	{
		if((c == '\r') || (c == '\n'))
		{
			uint8 skip = (c == '\n') && (REM_u8LastChar == '\r');
			REM_u8LastChar = c;
			if(!skip)
			{
				UI_voidNewLine();
				REM_voidHandleLine();
			}
			continue;
		}
		REM_u8LastChar = c;

		if((c == '\b') || (c == 0x7F))
		{
			if(REM_u8InputLen > 0)
			{
				REM_u8InputLen--;
				REM_au8Input[REM_u8InputLen] = '\0';
				UI_voidPrintP(TXT("\b \b"));
			}
		}
		else if((c >= ' ') && (c <= '~'))
		{
			if(REM_u8InputLen < REM_INPUT_MAX)
			{
				REM_au8Input[REM_u8InputLen++] = c;
				REM_au8Input[REM_u8InputLen]   = '\0';
				UI_voidPrintChar(REM_u8Masked ? '*' : c);
			}
		}
	}
}

void REM_voidNotifyBegin(void)
{
	UI_voidNewLine();
}

void REM_voidNotifyEnd(void)
{
	UI_voidNewLine();

	if(REM_pcPrompt != NULL)
	{
		UI_voidPrintP(REM_pcPrompt);
		for(uint8 i = 0; i < REM_u8InputLen; i++)
		{
			UI_voidPrintChar(REM_u8Masked ? '*' : REM_au8Input[i]);
		}
	}
}
