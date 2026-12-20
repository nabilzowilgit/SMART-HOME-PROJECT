#ifndef HALL_KEYPAD_KEYPAD_INIT_H_
#define HALL_KEYPAD_KEYPAD_INIT_H_

#include "../../SERV/std_types.h"

#define NOTHING_PRESSED	0x00

void  Keypad_vidInit();
void  Keypad_vidOff(void);
void  Keypad_vidOn(void);
uint8 Keypad_u8Stat();// for normal keypad (Patern)
uint8 Keypad_u8CharStat();// multitap keypad



#endif
