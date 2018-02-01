//#pragma once
#include <stdio.h>
#include <stdint.h>
#include <conio.h>
#include <Windows.h>
//#include <windows.graphics.h>

typedef enum
{
	BLACK,
	BLUE,
	GREEN,
	CYAN,
	RED,
	MAGENTA,
	YELLOW,
	WHITE,
	GRAY,
	LIGHT_BLUE,
	LIGHT_GREEN,
	LIGHT_CYAN,
	LIGHT_RED,
	LIGHT_MAGENTA,
	LIGHT_YELLOW,
	BTIGHT_WHITE,
}COLOR4_t;
void gotoxy(uint16_t x, uint16_t y);
void set_color(COLOR4_t Text_Color, COLOR4_t BackGND_Text_Color);
void show_cursor(DWORD size);
void hide_cursor();
void full_screen();
void exit_fullScreen();
void clrscr();
BOOL checkKey(int key);
