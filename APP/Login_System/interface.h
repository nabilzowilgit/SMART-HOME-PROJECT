#ifndef APP_LOGIN_SYSTEM_INTERFACE_H_
#define APP_LOGIN_SYSTEM_INTERFACE_H_

#define LOG_IN		(uint8)"1. LOG IN"
#define REGISTER	(uint8)"2. REGISTER"
#define NL			'\r'

void Print_LogInList(void);
void Print_1thAdminReg(void);
void Print_TerLogin(uint8 *name, uint8 *pass);
void Print_KeypadLogin(uint8 *name, uint8 *pass);

#endif
