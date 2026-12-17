// ============================================================
//  theme.h - DIZAYN SOZLAMALARI: ranglar, o'lchamlar, matnlar
//  Ko'rinishni o'zgartirmoqchi bo'lsangiz FAQAT shu faylni tahrirlang.
//  Til: TIL_UZ 1 = o'zbekcha, 0 = inglizcha
// ============================================================
#pragma once
#define TIL_UZ 1

// ----- Rang: 0xRRGGBB -----
namespace Rang {
    const unsigned FON        = 0x0F172A;   // oyna foni
    const unsigned TUGMA      = 0x1E293B;   // tugma foni
    const unsigned TUGMA_HOVER= 0x334155;   // tugma ustiga kelganda
    const unsigned CHEGARA    = 0x475569;   // tugma chegarasi
    const unsigned TOR        = 0x3B4A5E;   // taxta chiziqlari
    const unsigned X          = 0x38BDF8;   // X rangi (havorang)
    const unsigned O          = 0xF4506E;   // O rangi (qizil-pushti)
    const unsigned YUTUQ      = 0xFBBF24;   // yutuq chizig'i
    const unsigned REJIM      = 0x60A5FA;   // "Rejim:" matni
    const unsigned MATN       = 0xF1F5F9;   // oddiy matn
    const unsigned NAVBAT     = 0xFBBF24;   // "Navbat" matni
    const unsigned G_OLIB     = 0x4ADE80;   // g'olib matni
    const unsigned SOKIN      = 0x94A3B8;   // kichik maslahat matni
    const unsigned KATAK_HOVER= 0x1E293B;   // bo'sh katak ustiga kelganda
}

// ----- O'lcham (mantiqiy piksel; DPI ga qarab o'zi kattalashadi) -----
namespace Olcham {
    const int OYNA_W = 420, OYNA_H = 580;

    const int TAXTA_X = 45, TAXTA_Y = 135, KATAK = 110;      // 3x110 = 330
    const int CHIZIQ_QALINLIK = 6;
    const int BELGI_QALINLIK  = 11;
    const int BELGI_CHEKINISH = 26;                          // X/O katak chetidan masofa

    const int MENYU_TUGMA_X = 60, MENYU_TUGMA_Y = 190;
    const int MENYU_TUGMA_W = 300, MENYU_TUGMA_H = 54, MENYU_ORALIQ = 18;
    const int MENYU_TUGMA_SONI = 4;

    const int ORQA_X = 310, ORQA_Y = 22, ORQA_W = 85, ORQA_H = 34;   // "< Menyu"
}

struct Tgm { int x, y, w, h; };
inline Tgm menyuTugma(int i) {
    return { Olcham::MENYU_TUGMA_X,
             Olcham::MENYU_TUGMA_Y + i * (Olcham::MENYU_TUGMA_H + Olcham::MENYU_ORALIQ),
             Olcham::MENYU_TUGMA_W, Olcham::MENYU_TUGMA_H };
}
inline Tgm orqaTugma() { return { Olcham::ORQA_X, Olcham::ORQA_Y, Olcham::ORQA_W, Olcham::ORQA_H }; }

// ----- Matnlar -----
namespace Matn {
#if TIL_UZ
    const wchar_t* const OYNA_SARLAVHA = L"Krestik-Nolik";
    const wchar_t* const MENYU_SARLAVHA= L"KRESTIK - NOLIK";
    const wchar_t* const MENYU_OSTI    = L"Rejimni tanlang";
    const wchar_t* const TUGMALAR[4]   = { L"2 o'yinchi (PvP)", L"Kompyuter - Oson",
                                           L"Kompyuter - Qiyin (Minimax)", L"Chiqish" };
    const wchar_t* const MENYU_MASLAHAT= L"[ESC] Chiqish";
    const wchar_t* const ORQA          = L"< Menyu";
    const wchar_t* const REJIM         = L"Rejim: ";
    const wchar_t* const REJIM_NOMI[3] = { L"2 o'yinchi (PvP)", L"Kompyuter - Oson", L"Kompyuter - Qiyin" };
    const wchar_t* const DURANG        = L"Durang: ";
    const wchar_t* const NAVBAT        = L"Navbat: O'yinchi ";
    const wchar_t* const NAVBAT_SIZ    = L"Navbat: Siz (X)";
    const wchar_t* const KOMP_OYLAYAPTI= L"Kompyuter o'ylamoqda...";
    const wchar_t* const GOLIB         = L"G'olib: O'yinchi ";
    const wchar_t* const SIZ_YUTDINGIZ = L"Siz yutdingiz!";
    const wchar_t* const KOMP_YUTDI    = L"Kompyuter yutdi!";
    const wchar_t* const DURANG_XABAR  = L"Durang!";
    const wchar_t* const MASLAHAT      = L"[M] Rejim   |   [R] Qayta   |   [ESC] Menyu";
    const wchar_t* const YANGI_RAUND   = L"Yangi raund uchun taxtani bosing";
#else
    const wchar_t* const OYNA_SARLAVHA = L"Tic-Tac-Toe";
    const wchar_t* const MENYU_SARLAVHA= L"TIC - TAC - TOE";
    const wchar_t* const MENYU_OSTI    = L"Choose a mode";
    const wchar_t* const TUGMALAR[4]   = { L"2 Players (PvP)", L"Computer - Easy",
                                           L"Computer - Hard (Minimax)", L"Exit" };
    const wchar_t* const MENYU_MASLAHAT= L"[ESC] Exit";
    const wchar_t* const ORQA          = L"< Menu";
    const wchar_t* const REJIM         = L"Mode: ";
    const wchar_t* const REJIM_NOMI[3] = { L"2 Players (PvP)", L"Computer - Easy", L"Computer - Hard" };
    const wchar_t* const DURANG        = L"Draws: ";
    const wchar_t* const NAVBAT        = L"Turn: Player ";
    const wchar_t* const NAVBAT_SIZ    = L"Turn: You (X)";
    const wchar_t* const KOMP_OYLAYAPTI= L"Computer is thinking...";
    const wchar_t* const GOLIB         = L"Winner: Player ";
    const wchar_t* const SIZ_YUTDINGIZ = L"You win!";
    const wchar_t* const KOMP_YUTDI    = L"Computer wins!";
    const wchar_t* const DURANG_XABAR  = L"Draw!";
    const wchar_t* const MASLAHAT      = L"[M] Switch Mode   |   [R] Reset   |   [ESC] Menu";
    const wchar_t* const YANGI_RAUND   = L"Click the board for a new round";
#endif
}
