#ifndef APP_CONFIG_APP_CONFIG_H_
#define APP_CONFIG_APP_CONFIG_H_

#define CFG_ADMIN_NAME			"admin"
#define CFG_ADMIN_PASS			"1234567"
#define CFG_MAX_TRIES			3

#define CFG_AC_ON_TEMP			28
#define CFG_AC_OFF_TEMP			21

#define CFG_DOOR_CLOSED_ANGLE	0
#define CFG_DOOR_OPEN_ANGLE		90

#define CFG_TICK_MS				20
#define CFG_MS(ms)				((uint16)((ms) / CFG_TICK_MS))

#define CFG_TEMP_PERIOD			CFG_MS(500)
#define CFG_LCD_MSG_TIME		CFG_MS(1500)
#define CFG_KEYPAD_TIMEOUT		CFG_MS(60000)

#define CFG_NEWLINE				"\r"

#endif
