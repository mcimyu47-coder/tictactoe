// game.h - O'YIN HOLATI (rejim, hisob, navbat). Kodi -> game.cpp
// Chizish ham, Windows ham yo'q: faqat "o'yin hozir qanday holatda".
#pragma once
#include "logic.h"

enum class Rejim { PvP, KompOson, KompQiyin };
enum class Ekran { Menyu, Taxta };

struct Oyin {
    Ekran ekran = Ekran::Menyu;
    Rejim rejim = Rejim::PvP;
    Board taxta = yangiTaxta();
    char  navbat = 'X';
    char  golibB = ' ';         // g'olib belgisi (' ' = yo'q)
    bool  tugadi = false;
    int   hisobX = 0, hisobO = 0, durang = 0;
    bool  chiziqBor = false;
    int   chiziq[3] = {0, 0, 0};
};

void oyinniBoshlash(Oyin& o, Rejim r);   // yangi o'yin, hisob nolga
void taxtaniTozalash(Oyin& o);           // [R] - hisob saqlanadi
void rejimniAlmashtirish(Oyin& o);       // [M] - PvP -> Oson -> Qiyin -> PvP
bool katakBosildi(Oyin& o, int katak);   // odam yurishi; true = yurish bo'ldi
bool kompyuterNavbatidami(const Oyin& o);
void kompyuterYuradi(Oyin& o);
