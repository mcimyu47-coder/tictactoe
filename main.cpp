// ============================================================
//  main.cpp - OYNA va HODISALAR (sichqoncha, klaviatura, taymer)
//  Bu fayl faqat "ulovchi": hodisani oladi -> game.h ga aytadi -> render.h ga chizdiradi.
// ============================================================
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include "game.h"
#include "render.h"
#include "theme.h"

#ifdef _MSC_VER
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#endif

static Oyin  g_oyin;
static float g_olcham = 1.0f;
static int   g_hover  = -1;
static const UINT_PTR TAYMER_AI = 1;
static const UINT     AI_KECHIKISH_MS = 450;     // kompyuter "o'ylashi"

static void qaytaChizish(HWND h) { InvalidateRect(h, nullptr, FALSE); }

static void kompyuterniKutish(HWND h) {
    if (kompyuterNavbatidami(g_oyin)) SetTimer(h, TAYMER_AI, AI_KECHIKISH_MS, nullptr);
}

static void taymerniToxtatish(HWND h) { KillTimer(h, TAYMER_AI); }

static void menyugaQaytish(HWND h) {
    taymerniToxtatish(h);
    g_oyin.ekran = Ekran::Menyu;
    g_hover = -1;
    qaytaChizish(h);
}

static void sichqonchaBosildi(HWND h, int x, int y) {
    int id = nimaUstida(g_oyin, x, y);
    if (id < 0) return;

    if (g_oyin.ekran == Ekran::Menyu) {
        if (id == 0) oyinniBoshlash(g_oyin, Rejim::PvP);
        else if (id == 1) oyinniBoshlash(g_oyin, Rejim::KompOson);
        else if (id == 2) oyinniBoshlash(g_oyin, Rejim::KompQiyin);
        else { DestroyWindow(h); return; }
        g_hover = -1;
    } else if (id == 10) {
        menyugaQaytish(h);
        return;
    } else if (id >= 100) {
        if (katakBosildi(g_oyin, id - 100)) kompyuterniKutish(h);
    }
    qaytaChizish(h);
}

static void tugmaBosildi(HWND h, WPARAM k) {
    if (k == VK_ESCAPE) {
        if (g_oyin.ekran == Ekran::Menyu) DestroyWindow(h);
        else menyugaQaytish(h);
        return;
    }
    if (g_oyin.ekran != Ekran::Taxta) return;
    if (k == 'R') { taymerniToxtatish(h); taxtaniTozalash(g_oyin); }
    else if (k == 'M') { taymerniToxtatish(h); rejimniAlmashtirish(g_oyin); }
    else return;
    qaytaChizish(h);
}

static LRESULT CALLBACK OynaFunksiyasi(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        RECT r; GetClientRect(h, &r);
        int W = r.right, H = r.bottom;
        // qo'sh bufer: miltillamasdan chizish uchun
        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, W, H);
        HGDIOBJ eski = SelectObject(mem, bmp);
        chizish(mem, W, H, g_olcham, g_oyin, g_hover);
        BitBlt(dc, 0, 0, W, H, mem, 0, 0, SRCCOPY);
        SelectObject(mem, eski);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEMOVE: {
        int id = nimaUstida(g_oyin, (int)(LOWORD(l) / g_olcham), (int)(HIWORD(l) / g_olcham));
        if (id != g_hover) { g_hover = id; qaytaChizish(h); }
        return 0;
    }
    case WM_SETCURSOR:
        if (LOWORD(l) == HTCLIENT) {
            SetCursor(LoadCursor(nullptr, g_hover >= 0 ? IDC_HAND : IDC_ARROW));
            return TRUE;
        }
        break;
    case WM_LBUTTONDOWN:
        sichqonchaBosildi(h, (int)(LOWORD(l) / g_olcham), (int)(HIWORD(l) / g_olcham));
        return 0;
    case WM_KEYDOWN:
        tugmaBosildi(h, w);
        return 0;
    case WM_TIMER:
        if (w == TAYMER_AI) {
            taymerniToxtatish(h);
            kompyuterYuradi(g_oyin);
            qaytaChizish(h);
        }
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(h, m, w, l);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int korsatish) {
    SetProcessDPIAware();                               // yuqori DPI ekranda xira bo'lmasligi uchun
    HDC ekran = GetDC(nullptr);
    g_olcham = GetDeviceCaps(ekran, LOGPIXELSX) / 96.0f;
    ReleaseDC(nullptr, ekran);

    std::srand((unsigned)std::time(nullptr));
    renderInit();

    WNDCLASSA wc = {};
    wc.lpfnWndProc = OynaFunksiyasi;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = "KrestikNolikOyna";
    RegisterClassA(&wc);

    DWORD uslub = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;   // o'lchami o'zgarmaydi
    RECT r = { 0, 0, (LONG)(Olcham::OYNA_W * g_olcham), (LONG)(Olcham::OYNA_H * g_olcham) };
    AdjustWindowRect(&r, uslub, FALSE);
    int ow = r.right - r.left, oh = r.bottom - r.top;
    int ox = (GetSystemMetrics(SM_CXSCREEN) - ow) / 2, oy = (GetSystemMetrics(SM_CYSCREEN) - oh) / 2;

    char sarlavha[64];
    WideCharToMultiByte(CP_ACP, 0, Matn::OYNA_SARLAVHA, -1, sarlavha, sizeof(sarlavha), nullptr, nullptr);
    HWND h = CreateWindowA(wc.lpszClassName, sarlavha, uslub, ox, oy, ow, oh,
                           nullptr, nullptr, hInst, nullptr);
    ShowWindow(h, korsatish);
    UpdateWindow(h);

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    renderShutdown();
    return (int)msg.wParam;
}
