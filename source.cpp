#include <iostream>
#include "Editor.h"

using namespace std;

int main()
{
     drawDreamPadPage();
     char c = _getch();
    SetConsoleSettings();

    Editor editor;

    editor.start();

    return 0;
}
