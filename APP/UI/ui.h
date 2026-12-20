#ifndef APP_UI_UI_H_
#define APP_UI_UI_H_

#include <avr/pgmspace.h>
#include "../../SERV/std_types.h"

#define TXT(s)			PSTR(s)

#define UI_LCD_COLS		16

void UI_voidPrintChar(uint8 c);
void UI_voidPrint(const uint8 *str);
void UI_voidPrintP(const char *str);
void UI_voidPrintLnP(const char *str);
void UI_voidNewLine(void);
void UI_voidPrintNum(uint16 num);

void UI_voidLcdClear(void);
void UI_voidLcdLine(uint8 row, const uint8 *str);
void UI_voidLcdLineP(uint8 row, const char *str);
void UI_voidLcdShowP(const char *line0, const char *line1);
void UI_voidLcdGoto(uint8 row, uint8 col);
void UI_voidLcdChar(uint8 c);

void   UI_voidFormatStatus(uint8 *line0, uint8 *line1);
uint8  UI_u8NumToStr(uint16 num, uint8 *out);
uint16 UI_u16ParseNum(const uint8 *str);
void   UI_voidStrCopy(uint8 *dst, const uint8 *src, uint8 max);

#define UI_NOT_A_NUMBER		0xFFFF

#endif
