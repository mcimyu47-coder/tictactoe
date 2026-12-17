// ============================================================
//  game.cpp - O'YIN HOLATI: hisob, navbat, rejim, kompyuter yurishi
//  logic.h dan qoidalarni oladi. Chizishni bilmaydi.
// ============================================================
#include "game.h"
#include <exception>

void taxtaniTozalash(Oyin& o) {
    o.taxta = yangiTaxta();
    o.navbat = 'X';
    o.golibB = ' ';
    o.tugadi = false;
    o.chiziqBor = false;
}

void oyinniBoshlash(Oyin& o, Rejim r) {
    o.ekran = Ekran::Taxta;
    o.rejim = r;
    o.hisobX = o.hisobO = o.durang = 0;
    taxtaniTozalash(o);
}

void rejimniAlmashtirish(Oyin& o) {
    Rejim keyingi = o.rejim == Rejim::PvP       ? Rejim::KompOson
                  : o.rejim == Rejim::KompOson  ? Rejim::KompQiyin
                                                : Rejim::PvP;
    oyinniBoshlash(o, keyingi);
}

// Bitta yurishni qo'llaydi va g'olib / durangni tekshiradi
static void yurishniQollash(Oyin& o, int katak) {
    yurish(o.taxta, katak, o.navbat);
    char g = golib(o.taxta);
    if (g != ' ') {
        o.tugadi = true;
        o.golibB = g;
        if (g == 'X') o.hisobX++; else o.hisobO++;
        o.chiziqBor = golibChizigi(o.taxta, o.chiziq);
    } else if (toldimi(o.taxta)) {
        o.tugadi = true;
        o.durang++;
    } else {
        o.navbat = keyingiOyinchi(o.navbat);
    }
}

bool kompyuterNavbatidami(const Oyin& o) {
    return o.ekran == Ekran::Taxta && !o.tugadi &&
           o.rejim != Rejim::PvP && o.navbat == 'O';
}

bool katakBosildi(Oyin& o, int katak) {
    if (o.tugadi) { taxtaniTozalash(o); return false; }   // o'yin tugagan: yangi raund
    if (kompyuterNavbatidami(o)) return false;
    try { yurishniQollash(o, katak); }
    catch (const std::exception&) { return false; }       // band katak - hech narsa bo'lmaydi
    return true;
}

void kompyuterYuradi(Oyin& o) {
    if (!kompyuterNavbatidami(o)) return;
    int k = (o.rejim == Rejim::KompOson) ? aiOson(o.taxta) : aiQiyin(o.taxta, 'O');
    if (k >= 0) yurishniQollash(o, k);
}
