#pragma once

#include <iostream>
#include <windows.h>
#include <conio.h>
#include <math.h>

using namespace std;

void getRowColbyLeftClick(int& rpos, int& cpos);

void gotoRowCol(int rpos, int cpos);

void color(int k);

void hideConsoleCursor();

void SetConsoleSettings();

void DrawEditorUI();
void drawstatusbar(const char* m, int l, int c);
void drawDreamPadPage();