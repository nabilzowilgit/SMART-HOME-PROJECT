#ifndef APP_DEVICES_DEVICES_H_
#define APP_DEVICES_DEVICES_H_

#include "../../SERV/std_types.h"

#define DEV_LAMPS_COUNT		5

#define DEV_OFF				0
#define DEV_ON				1

#define DEV_DOOR_CLOSED		0
#define DEV_DOOR_OPEN		1

#define DEV_TEMP_CHANGED	0x01
#define DEV_AC_CHANGED		0x02

void  DEV_voidInit(void);

void  DEV_voidSetLamp(uint8 lamp, uint8 state);
uint8 DEV_u8GetLamp(uint8 lamp);

void  DEV_voidSetDimmer(uint8 percent);
uint8 DEV_u8GetDimmer(void);

void  DEV_voidSetDoor(uint8 open);
uint8 DEV_u8GetDoor(void);

uint8 DEV_u8UpdateTemperature(void);
uint8 DEV_u8GetTemp(void);
uint8 DEV_u8GetAC(void);

uint8 DEV_u8TakeChanged(void);
void  DEV_voidAllOff(void);

#endif
