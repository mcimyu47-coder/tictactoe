// logic.h - O'YIN QOIDALARI va KOMPYUTER AI (e'lonlar). Kodi -> logic.cpp
// Bu modul Windows/ekran haqida hech narsa bilmaydi.
#pragma once
#include <array>

using Board = std::array<char, 9>;   // 9 katak: ' ', 'X' yoki 'O'

Board yangiTaxta();
void  yurish(Board& t, int katak, char oyinchi);   // band bo'lsa throw
char  golib(const Board& t);                       // 'X', 'O' yoki ' '
bool  golibChizigi(const Board& t, int katak[3]);  // yutuq chizig'i kataklari
bool  toldimi(const Board& t);
char  keyingiOyinchi(char hozirgi);

int   aiOson(const Board& t);                      // tasodifiy bo'sh katak
int   aiQiyin(const Board& t, char ai);            // Minimax - yutqazmaydi
