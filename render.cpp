// ============================================================
//  render.cpp - CHIZISH (GDI+ bilan silliq grafika)
//  O'yin qoidalari YO'Q: faqat Oyin holatini o'qib, rasm chizadi.
//  Ranglar, o'lchamlar va matnlar -> theme.h
// ============================================================
#include <windows.h>
#include <algorithm>
using std::min;
using std::max;
#include <gdiplus.h>
#include <string>
#include "render.h"
#include "theme.h"

#ifdef _MSC_VER
#pragma comment(lib, "gdiplus.lib")
#endif

using namespace Gdiplus;

static ULONG_PTR g_token = 0;

void renderInit() {
    GdiplusStartupInput in;
    GdiplusStartup(&g_token, &in, nullptr);
}
void renderShutdown() { GdiplusShutdown(g_token); }

// ---------- kichik yordamchilar ----------
static Color rgb(unsigned c, BYTE a = 255) {
    return Color(a, (c >> 16) & 255, (c >> 8) & 255, c & 255);
}

static bool ichida(const Tgm& t, int x, int y) {
    return x >= t.x && x < t.x + t.w && y >= t.y && y < t.y + t.h;
}

static void yumaloqYol(GraphicsPath& p, REAL x, REAL y, REAL w, REAL h, REAL r) {
    REAL d = r * 2;
    p.AddArc(x, y, d, d, 180, 90);
    p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
}

static void matn(Graphics& g, const std::wstring& s, RectF r, REAL olcham, bool qalin,
                 unsigned rang, StringAlignment h = StringAlignmentNear,
                 StringAlignment v = StringAlignmentCenter) {
    FontFamily fam(L"Segoe UI");
    Font font(&fam, olcham, qalin ? FontStyleBold : FontStyleRegular, UnitPixel);
    StringFormat fmt;
    fmt.SetAlignment(h);
    fmt.SetLineAlignment(v);
    SolidBrush br(rgb(rang));
    g.DrawString(s.c_str(), -1, &font, r, &fmt, &br);
}

static void tugmaChizish(Graphics& g, const Tgm& t, const wchar_t* yozuv, bool hover, REAL shrift) {
    GraphicsPath yol;
    yumaloqYol(yol, (REAL)t.x, (REAL)t.y, (REAL)t.w, (REAL)t.h, 10);
    SolidBrush fon(rgb(hover ? Rang::TUGMA_HOVER : Rang::TUGMA));
    Pen chegara(rgb(Rang::CHEGARA), 1.5f);
    g.FillPath(&fon, &yol);
    g.DrawPath(&chegara, &yol);
    matn(g, yozuv, RectF((REAL)t.x, (REAL)t.y, (REAL)t.w, (REAL)t.h), shrift, true,
         Rang::MATN, StringAlignmentCenter);
}

static PointF katakMarkazi(int katak) {
    int q = katak / 3, u = katak % 3;
    return PointF((REAL)(Olcham::TAXTA_X + u * Olcham::KATAK + Olcham::KATAK / 2),
                  (REAL)(Olcham::TAXTA_Y + q * Olcham::KATAK + Olcham::KATAK / 2));
}

static void yumaloqQalam(Pen& p) {
    p.SetStartCap(LineCapRound);
    p.SetEndCap(LineCapRound);
}

// ---------- menyu ekrani ----------
static void menyuChizish(Graphics& g, int hover) {
    matn(g, Matn::MENYU_SARLAVHA, RectF(0, 70, (REAL)Olcham::OYNA_W, 50), 38, true,
         Rang::X, StringAlignmentCenter);
    matn(g, Matn::MENYU_OSTI, RectF(0, 125, (REAL)Olcham::OYNA_W, 30), 17, false,
         Rang::SOKIN, StringAlignmentCenter);
    for (int i = 0; i < Olcham::MENYU_TUGMA_SONI; i++)
        tugmaChizish(g, menyuTugma(i), Matn::TUGMALAR[i], hover == i, 18);
    matn(g, Matn::MENYU_MASLAHAT, RectF(0, (REAL)Olcham::OYNA_H - 50, (REAL)Olcham::OYNA_W, 30),
         14, false, Rang::SOKIN, StringAlignmentCenter);
}

// ---------- o'yin ekrani ----------
static std::wstring holatMatni(const Oyin& o, unsigned& rang) {
    rang = Rang::NAVBAT;
    if (o.tugadi) {
        if (o.golibB == ' ') return Matn::DURANG_XABAR;
        rang = Rang::G_OLIB;
        if (o.rejim == Rejim::PvP) return std::wstring(Matn::GOLIB) + (wchar_t)o.golibB + L"!";
        return o.golibB == 'X' ? Matn::SIZ_YUTDINGIZ : Matn::KOMP_YUTDI;
    }
    if (o.rejim == Rejim::PvP) return std::wstring(Matn::NAVBAT) + (wchar_t)o.navbat;
    return o.navbat == 'X' ? Matn::NAVBAT_SIZ : Matn::KOMP_OYLAYAPTI;
}

static void taxtaChizish(Graphics& g, const Oyin& o, int hover) {
    const int K = Olcham::KATAK, X0 = Olcham::TAXTA_X, Y0 = Olcham::TAXTA_Y;

    // ustiga kelingan bo'sh katak
    if (!o.tugadi && !kompyuterNavbatidami(o) && hover >= 100) {
        int k = hover - 100;
        if (o.taxta[k] == ' ') {
            SolidBrush br(rgb(Rang::KATAK_HOVER));
            g.FillRectangle(&br, X0 + (k % 3) * K, Y0 + (k / 3) * K, K, K);
        }
    }

    // to'r
    Pen tor(rgb(Rang::TOR), (REAL)Olcham::CHIZIQ_QALINLIK);
    yumaloqQalam(tor);
    for (int i = 1; i < 3; i++) {
        g.DrawLine(&tor, (REAL)(X0 + i * K), (REAL)Y0 + 4, (REAL)(X0 + i * K), (REAL)(Y0 + 3 * K) - 4);
        g.DrawLine(&tor, (REAL)X0 + 4, (REAL)(Y0 + i * K), (REAL)(X0 + 3 * K) - 4, (REAL)(Y0 + i * K));
    }

    // X va O
    Pen px(rgb(Rang::X), (REAL)Olcham::BELGI_QALINLIK);
    Pen po(rgb(Rang::O), (REAL)Olcham::BELGI_QALINLIK);
    yumaloqQalam(px);
    yumaloqQalam(po);
    const REAL ch = (REAL)Olcham::BELGI_CHEKINISH;
    for (int k = 0; k < 9; k++) {
        if (o.taxta[k] == ' ') continue;
        REAL x = (REAL)(X0 + (k % 3) * K), y = (REAL)(Y0 + (k / 3) * K);
        if (o.taxta[k] == 'X') {
            g.DrawLine(&px, x + ch, y + ch, x + K - ch, y + K - ch);
            g.DrawLine(&px, x + K - ch, y + ch, x + ch, y + K - ch);
        } else {
            g.DrawEllipse(&po, x + ch, y + ch, (REAL)K - 2 * ch, (REAL)K - 2 * ch);
        }
    }

    // yutuq chizig'i
    if (o.tugadi && o.chiziqBor) {
        PointF a = katakMarkazi(o.chiziq[0]), c = katakMarkazi(o.chiziq[2]);
        REAL dx = c.X - a.X, dy = c.Y - a.Y;
        REAL uz = sqrtf(dx * dx + dy * dy);
        REAL ex = dx / uz * K * 0.38f, ey = dy / uz * K * 0.38f;   // chetga biroz uzaytirish
        Pen shu(rgb(Rang::YUTUQ, 70), 22);
        Pen chiziq(rgb(Rang::YUTUQ, 235), 7);
        yumaloqQalam(shu);
        yumaloqQalam(chiziq);
        g.DrawLine(&shu, a.X - ex, a.Y - ey, c.X + ex, c.Y + ey);
        g.DrawLine(&chiziq, a.X - ex, a.Y - ey, c.X + ex, c.Y + ey);
    }
}

static void oyinEkraniChizish(Graphics& g, const Oyin& o, int hover) {
    const REAL W = (REAL)Olcham::OYNA_W;

    matn(g, std::wstring(Matn::REJIM) + Matn::REJIM_NOMI[(int)o.rejim],
         RectF(30, 20, 270, 36), 18, true, Rang::REJIM);
    tugmaChizish(g, orqaTugma(), Matn::ORQA, hover == 10, 15);

    std::wstring hisob = L"X: " + std::to_wstring(o.hisobX) + L"   |   O: " + std::to_wstring(o.hisobO) +
                         L"   |   " + Matn::DURANG + std::to_wstring(o.durang);
    matn(g, hisob, RectF(30, 70, W - 60, 30), 17, true, Rang::MATN);

    taxtaChizish(g, o, hover);

    unsigned rang;
    std::wstring holat = holatMatni(o, rang);
    matn(g, holat, RectF(30, 488, W - 60, 32), 19, true, rang);
    matn(g, o.tugadi ? Matn::YANGI_RAUND : Matn::MASLAHAT, RectF(30, 526, W - 60, 28), 14, false, Rang::SOKIN);
}

// ---------- umumiy kirish nuqtalari ----------
void chizish(HDC hdc, int pw, int ph, float olcham, const Oyin& o, int hover) {
    Graphics g(hdc);
    g.Clear(rgb(Rang::FON));
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    g.ScaleTransform(olcham, olcham);
    (void)pw; (void)ph;

    if (o.ekran == Ekran::Menyu) menyuChizish(g, hover);
    else                         oyinEkraniChizish(g, o, hover);
}

int nimaUstida(const Oyin& o, int x, int y) {
    if (o.ekran == Ekran::Menyu) {
        for (int i = 0; i < Olcham::MENYU_TUGMA_SONI; i++)
            if (ichida(menyuTugma(i), x, y)) return i;
        return -1;
    }
    if (ichida(orqaTugma(), x, y)) return 10;
    int bx = x - Olcham::TAXTA_X, by = y - Olcham::TAXTA_Y;
    if (bx >= 0 && by >= 0 && bx < 3 * Olcham::KATAK && by < 3 * Olcham::KATAK)
        return 100 + (by / Olcham::KATAK) * 3 + bx / Olcham::KATAK;
    return -1;
}
