#ifndef APP_SYSTEM_SYSTEM_H_
#define APP_SYSTEM_SYSTEM_H_

#include "../../SERV/std_types.h"

void   SYS_voidInit(void);

uint16 SYS_u16Ticks(void);
uint16 SYS_u16Elapsed(uint16 since);

uint8  SYS_u8AdminLogged(void);
void   SYS_voidSetAdminLogged(uint8 logged);
uint8  SYS_u8KeypadAllowed(void);
void   SYS_voidSetKeypadAllowed(uint8 allowed);

void   SYS_voidLockdown(void);

#endif
