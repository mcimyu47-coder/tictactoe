// render.h - CHIZISH: e'lonlar. Kodi -> render.cpp
#pragma once
#include <windows.h>
#include "game.h"

void renderInit();
void renderShutdown();

// hdc ga butun oynani chizadi. olcham = DPI masshtabi (1.0 = 100%)
void chizish(HDC hdc, int pikselW, int pikselH, float olcham, const Oyin& o, int hover);

// Sichqoncha (mantiqiy koordinata) nima ustida?
//   -1 = hech narsa, 0..3 = menyu tugmalari, 10 = "< Menyu", 100..108 = taxta katagi
int nimaUstida(const Oyin& o, int x, int y);
