#include <avr/pgmspace.h>

#include "../../SERV/std_types.h"

#include "../../MCAL/UART/UART_Init.h"
#include "../../HAL/LCD/lcd_Init.h"

#include "../Config/app_config.h"
#include "../Devices/devices.h"
#include "ui.h"

void UI_voidPrintChar(uint8 c)
{
	USART_voidSendData(c);
}

void UI_voidPrint(const uint8 *str)
{
	while(*str != '\0')
	{
		USART_voidSendData(*str++);
	}
}

void UI_voidPrintP(const char *str)
{
	uint8 c;
	while((c = pgm_read_byte(str++)) != '\0')
	{
		USART_voidSendData(c);
	}
}

void UI_voidNewLine(void)
{
	UI_voidPrintP(TXT(CFG_NEWLINE));
}

void UI_voidPrintLnP(const char *str)
{
	UI_voidPrintP(str);
	UI_voidNewLine();
}

void UI_voidPrintNum(uint16 num)
{
	uint8 buf[6];
	UI_u8NumToStr(num, buf);
	UI_voidPrint(buf);
}

void UI_voidLcdClear(void)
{
	LCD_vid4BitWriteCmd(LCD_CMD_CLEAR_DIS);
}

void UI_voidLcdGoto(uint8 row, uint8 col)
{
	LCD_vid4BitGoto(row, col);
}

void UI_voidLcdChar(uint8 c)
{
	LCD_vid4BitWriteChar(c);
}

void UI_voidLcdLine(uint8 row, const uint8 *str)
{
	uint8 col = 0;

	LCD_vid4BitGoto(row, 0);
	while((col < UI_LCD_COLS) && (str[col] != '\0'))
	{
		LCD_vid4BitWriteChar(str[col]);
		col++;
	}
	for(; col < UI_LCD_COLS; col++)
	{
		LCD_vid4BitWriteChar(' ');
	}
}

void UI_voidLcdLineP(uint8 row, const char *str)
{
	uint8 col = 0;
	uint8 c;

	LCD_vid4BitGoto(row, 0);
	while((col < UI_LCD_COLS) && ((c = pgm_read_byte(str)) != '\0'))
	{
		LCD_vid4BitWriteChar(c);
		str++;
		col++;
	}
	for(; col < UI_LCD_COLS; col++)
	{
		LCD_vid4BitWriteChar(' ');
	}
}

void UI_voidLcdShowP(const char *line0, const char *line1)
{
	UI_voidLcdLineP(0, line0);
	UI_voidLcdLineP(1, line1);
}

uint8 UI_u8NumToStr(uint16 num, uint8 *out)
{
	uint8 tmp[5];
	uint8 n = 0, i = 0;

	do
	{
		tmp[n++] = (uint8)('0' + (num % 10));
		num /= 10;
	} while(num);

	while(n)
	{
		out[i++] = tmp[--n];
	}
	out[i] = '\0';

	return i;
}

uint16 UI_u16ParseNum(const uint8 *str)
{
	uint16 value = 0;

	if(str[0] == '\0')
	{
		return UI_NOT_A_NUMBER;
	}

	for(uint8 i = 0; str[i] != '\0'; i++)
	{
		if((str[i] < '0') || (str[i] > '9') || (i >= 4))
		{
			return UI_NOT_A_NUMBER;
		}
		value = (value * 10) + (str[i] - '0');
	}

	return value;
}

void UI_voidStrCopy(uint8 *dst, const uint8 *src, uint8 max)
{
	uint8 i = 0;
	while((i < max) && (src[i] != '\0'))
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
}

static void UI_voidPutNum(uint8 *buf, uint8 width, uint16 num)
{
	uint8 digits[6];
	uint8 len = UI_u8NumToStr(num, digits);

	for(uint8 i = 0; i < width; i++)
	{
		buf[i] = ' ';
	}
	for(uint8 i = 0; (i < len) && (i < width); i++)
	{
		buf[width - len + i] = digits[i];
	}
}

void UI_voidFormatStatus(uint8 *line0, uint8 *line1)
{
	uint8 i;
	uint8 temp = DEV_u8GetTemp();

	line0[0] = 'L';
	line0[1] = ':';
	for(i = 0; i < DEV_LAMPS_COUNT; i++)
	{
		line0[2 + i] = DEV_u8GetLamp(i + 1) ? '1' : '0';
	}
	line0[7]  = ' ';
	line0[8]  = 'D';
	line0[9]  = 'I';
	line0[10] = 'M';
	line0[11] = ':';
	UI_voidPutNum(&line0[12], 3, DEV_u8GetDimmer());
	line0[15] = '%';
	line0[16] = '\0';

	if(temp > 99) temp = 99;
	line1[0] = 'T';
	line1[1] = ':';
	UI_voidPutNum(&line1[2], 2, temp);
	line1[4]  = 'C';
	line1[5]  = ' ';
	line1[6]  = 'A';
	line1[7]  = 'C';
	line1[8]  = ':';
	if(DEV_u8GetAC())
	{
		line1[9] = 'O'; line1[10] = 'N'; line1[11] = ' ';
	}
	else
	{
		line1[9] = 'O'; line1[10] = 'F'; line1[11] = 'F';
	}
	line1[12] = ' ';
	line1[13] = 'D';
	line1[14] = ':';
	line1[15] = DEV_u8GetDoor() ? 'O' : 'C';
	line1[16] = '\0';
}
