// ============================================================
//  logic.cpp - O'YIN QOIDALARI va KOMPYUTER AI
//  Faqat mantiq: cout/cin ham, oyna ham, rang ham YO'Q.
// ============================================================
#include "logic.h"
#include <cstdlib>
#include <stdexcept>
#include <vector>

// 8 ta yutuq chizig'i jadvali
static const int CHIZIQ[8][3] = {
    {0,1,2}, {3,4,5}, {6,7,8},
    {0,3,6}, {1,4,7}, {2,5,8},
    {0,4,8}, {2,4,6}
};

Board yangiTaxta() {
    Board t;
    t.fill(' ');
    return t;
}

void yurish(Board& t, int katak, char oyinchi) {
    if (katak < 0 || katak > 8) throw std::out_of_range("Katak 0..8");
    if (t[katak] != ' ') throw std::runtime_error("Bu katak band!");
    t[katak] = oyinchi;
}

bool golibChizigi(const Board& t, int katak[3]) {
    for (int i = 0; i < 8; i++) {
        char a = t[CHIZIQ[i][0]];
        if (a != ' ' && a == t[CHIZIQ[i][1]] && a == t[CHIZIQ[i][2]]) {
            for (int k = 0; k < 3; k++) katak[k] = CHIZIQ[i][k];
            return true;
        }
    }
    return false;
}

char golib(const Board& t) {
    int c[3];
    return golibChizigi(t, c) ? t[c[0]] : ' ';
}

bool toldimi(const Board& t) {
    for (char c : t) if (c == ' ') return false;
    return true;
}

char keyingiOyinchi(char hozirgi) { return hozirgi == 'X' ? 'O' : 'X'; }

// ---------------- AI: Oson ----------------
int aiOson(const Board& t) {
    std::vector<int> bosh;
    for (int i = 0; i < 9; i++) if (t[i] == ' ') bosh.push_back(i);
    if (bosh.empty()) return -1;
    return bosh[std::rand() % bosh.size()];
}

// ---------------- AI: Qiyin (Minimax) ----------------
// Ball: ai yutsa musbat (tezroq yutish yaxshiroq), yutqazsa manfiy, durang 0.
static int minimax(Board& t, char navbat, char ai, int chuqurlik) {
    char g = golib(t);
    if (g == ai) return 10 - chuqurlik;
    if (g != ' ') return chuqurlik - 10;
    if (toldimi(t)) return 0;

    bool maksimal = (navbat == ai);
    int eng = maksimal ? -100 : 100;
    for (int i = 0; i < 9; i++) {
        if (t[i] != ' ') continue;
        t[i] = navbat;
        int ball = minimax(t, keyingiOyinchi(navbat), ai, chuqurlik + 1);
        t[i] = ' ';
        if (maksimal ? ball > eng : ball < eng) eng = ball;
    }
    return eng;
}

int aiQiyin(const Board& taxta, char ai) {
    Board t = taxta;
    std::vector<int> eng;
    int engBall = -100;
    for (int i = 0; i < 9; i++) {
        if (t[i] != ' ') continue;
        t[i] = ai;
        int ball = minimax(t, keyingiOyinchi(ai), ai, 1);
        t[i] = ' ';
        if (ball > engBall) { engBall = ball; eng.clear(); }
        if (ball == engBall) eng.push_back(i);
    }
    if (eng.empty()) return -1;
    return eng[std::rand() % eng.size()];   // teng yaxshilar orasidan tasodifiy
}
