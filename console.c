#include "console.h"

void gotoxy(uint16_t x, uint16_t y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void set_color(COLOR4_t Text_Color, COLOR4_t BackGND_Text_Color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), BackGND_Text_Color << 4 | Text_Color);
}

void show_cursor(DWORD size)
{
    CONSOLE_CURSOR_INFO Info;
    Info.bVisible = TRUE;
    Info.dwSize = size;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &Info);
}
void hide_cursor()
{
    CONSOLE_CURSOR_INFO Info;
    Info.bVisible = FALSE;
    Info.dwSize = 20;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &Info);
}
void full_screen()
{
    COORD XY;
    SetConsoleDisplayMode(GetStdHandle(STD_OUTPUT_HANDLE), 1, &XY);
}
void exit_fullScreen()
{
    COORD XY;
    SetConsoleDisplayMode(GetStdHandle(STD_OUTPUT_HANDLE), 0, &XY);
}
static void cls(HANDLE hConsole)
{
    COORD coordScreen = { 0, 0 };    // home for the cursor 
    DWORD cCharsWritten;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD dwConSize;

    // Get the number of character cells in the current buffer. 

    if (!GetConsoleScreenBufferInfo(hConsole, &csbi))
        return;
    dwConSize = csbi.dwSize.X * csbi.dwSize.Y;

    // Fill the entire screen with blanks.

    if (!FillConsoleOutputCharacter(hConsole, (TCHAR) ' ',
        dwConSize, coordScreen, &cCharsWritten))
        return;

    // Get the current text attribute.

    if (!GetConsoleScreenBufferInfo(hConsole, &csbi))
        return;

    // Set the buffer's attributes accordingly.

    if (!FillConsoleOutputAttribute(hConsole, csbi.wAttributes,
        dwConSize, coordScreen, &cCharsWritten)) 
        return;

    // Put the cursor at its home coordinates.

    SetConsoleCursorPosition(hConsole, coordScreen);
}
void clrscr()
{
    cls(GetStdHandle(STD_OUTPUT_HANDLE));
}
BOOL checkKey(int key)
{
    return (BOOL)GetAsyncKeyState(key);
}