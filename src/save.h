#ifndef SAVE_H
#define SAVE_H

#include "player.h"

// [ВАРИАНТ 9] Текстовая и бинарная сериализация
int saveGameText(Player* player, int day, int hour, const char* filename);
int loadGameText(Player** player, int* day, int* hour, const char* filename);

int saveGameBinary(Player* player, int day, int hour, const char* filename);
int loadGameBinary(Player** player, int* day, int* hour, const char* filename);

#endif