#include"mineutility.h"


void getRowColbyLeftClick(int& rpos, int& cpos)
{
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);

    DWORD Events;
    INPUT_RECORD InputRecord;

    SetConsoleMode(
        hInput,
        ENABLE_PROCESSED_INPUT |
        ENABLE_MOUSE_INPUT |
        ENABLE_EXTENDED_FLAGS
    );

    do
    {
        ReadConsoleInput(hInput, &InputRecord, 1, &Events);

        if (InputRecord.Event.MouseEvent.dwButtonState ==
            FROM_LEFT_1ST_BUTTON_PRESSED)
        {
            cpos = InputRecord.Event.MouseEvent.dwMousePosition.X;
            rpos = InputRecord.Event.MouseEvent.dwMousePosition.Y;

            break;
        }

    } while (true);
}


void gotoRowCol(int rpos, int cpos)
{
    COORD scrn;

    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);

    scrn.X = cpos;
    scrn.Y = rpos;

    SetConsoleCursorPosition(hOutput, scrn);
}


void color(int k)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleTextAttribute(hConsole, k);
}


void hideConsoleCursor()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(hConsole, &cursorInfo);

    cursorInfo.bVisible = false;

    SetConsoleCursorInfo(hConsole, &cursorInfo);
}


void SetConsoleSettings()
{
    HWND console = GetConsoleWindow();

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD bufferSize;

    bufferSize.X = 120;
    bufferSize.Y = 30;

    SetConsoleScreenBufferSize(hConsole, bufferSize);

    SMALL_RECT windowSize;

    windowSize.Left = 0;
    windowSize.Top = 0;
    windowSize.Right = 119;
    windowSize.Bottom = 29;

    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);

    //hideConsoleCursor();

    SetConsoleTitleA("DreamPad");
}


void DrawEditorUI()
{
    const int w = 120;
    const int h = 30;

    color(240);

    for (int row = 0; row < h; row++)
    {
        gotoRowCol(row, 0);

        for (int col = 0; col < w; col++)
        {
            cout << ' ';
        }
    }


    // TITLE

    color(253);

    gotoRowCol(1, 4);
    cout << "DreamPad";


    color(248);

    gotoRowCol(1, 14);
    cout << "| The blank page stares back with quiet eyes <3";


    // MENU

    color(253);

    gotoRowCol(3, 4);
    cout << "File";

    gotoRowCol(3, 14);
    cout << "Edit";

    gotoRowCol(3, 24);
    cout << "Search";

    gotoRowCol(3, 36);
    cout << "Theme";

    gotoRowCol(3, 48);
    cout << "Help";


    // SEPARATOR

    color(248);

    gotoRowCol(4, 0);

    for (int i = 0; i < w; i++)
    {
        cout << '-';
    }


    // EDITOR BORDER

    for (int row = 5; row < 28; row++)
    {
        gotoRowCol(row, 0);
        cout << '|';
    }


    for (int row = 5; row < 28; row++)
    {
        gotoRowCol(row, 119);
        cout << '|';
    }


    gotoRowCol(27, 0);

    cout << '+';

    for (int i = 0; i < 118; i++)
    {
        cout << '-';
    }

    cout << '+';


    // LINE NUMBERS

    color(248);

    for (int i = 1; i <= 20; i++)
    {
        gotoRowCol(5 + i, 3);

        if (i < 10)
            cout << "0" << i;
        else
            cout << i;
    }

    color(253);

    
    

   

    color(248);

    gotoRowCol(29, 0);

    for (int i = 0; i < w; i++)
    {
        cout << ' ';
    }


    color(253);

    gotoRowCol(29, 3);
    cout << "NORMAL";


    color(248);

    gotoRowCol(29, 18);
    cout << "Ln 1, Col 1";


    gotoRowCol(29, 38);
    cout << "DreamPad";


    color(253);

    gotoRowCol(6, 7);
}
void drawstatusbar(const char* mode, int line, int col)
{
    color(248);

    gotoRowCol(29, 0);

    for (int i = 0; i < 120; i++)
    {
        cout << ' ';
    }

    color(253);

    gotoRowCol(29, 3);
    cout << mode;

    color(248);

    gotoRowCol(29, 18);
    cout << "Ln " << line << ", Col " << col;

    color(253);

    gotoRowCol(29, 38);
    cout << "DreamPad";
}
// Add this function to mineutility.cpp

// Add this function to mineutility.cpp

void drawDreamPadPage()
{
    
    color(247); // white um 
    for (int row = 0; row < 30; row++)
    {
        gotoRowCol(row, 0);
        for (int col = 0; col < 120; col++) {
            cout << ' ';
        }
    }

    
    color(245); // pink
    gotoRowCol(10, 0);
    for (int i = 0; i < 120; i++) {
        cout << '=';
    }

    
    color(213); 
    gotoRowCol(14, 0);
    for (int i = 0; i < 120; i++) {
        cout << '=';
    }

    
    color(203);
    gotoRowCol(18, 0);
    for (int i = 0; i < 120; i++) {
        cout << '=';
    }

   
    color(253); 
    gotoRowCol(12, 50);
    cout << "D R E A M   P A D";
    hideConsoleCursor();
    // Wait for key press
    _getch();
}