// все что связано с персонажем
#ifndef PLAYER_H
#define PLAYER_H

#include "utils.h"

//вариант 9: состояние загрузки рюкзака
typedef enum {
    LOAD_STATE_LIGHT = 0, //налегке(<70%)
    LOAD_STATE_NORMAL,    //нормис(70%-100%)
    LOAD_STATE_OVERWEIGHT //перегруз(>100%)
} LoadState;

//структура рюкзака
typedef struct {
    int slots[MAX_ITEMS]; //массив(хранения предметов)
    int current_weight; //общий вес сейчас
    int max_weight; //максимальный
    LoadState state; //текущий статус
} Backpack;

//ЛАБА 7 структура статистики
typedef struct {
    int total_steps;    //всего шагов
    int resources_gathered;   //добыто ресурсов
    int heals_collected;   //собрано аптечек
    int monsters_killed;    //убито монстров
    int max_floor;     //рекорд этажа
    int max_dmg_dealt;     //макс. нанесенный урон
    int max_dmg_taken;    //макс. полученный урон
    double fastest_floor_sec; //рекорд скорости этажа
    double total_time_sec;  //всего времени в игре
} Stats;

//структура игрока
typedef struct {
    char name[MAX_NAME_LEN];
    int hp;
    int max_hp;
    int stamina; //выносливость
    int max_stamina;
    int gold;
    int x, y;
    Backpack backpack; //вложенная структура рюкзака
    int attack;
    int defense;
    int exp;
    Stats stats;
} Player;

//прототипы функций
Player* createPlayer(void); //создать игрока(выделить память под него)
void freePlayer(Player* player); //удалить игрока(очистить)
void checkInventory(Player* player, char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void swapItem(Player* player, char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void dropItem(Player* player, char item_names[MAX_ITEMS][MAX_NAME_LEN]);
void searchItemByName(Player* player, char item_names[MAX_ITEMS][MAX_NAME_LEN]); //поиск по названию
void reverseInventory(Player* player, char item_names[MAX_ITEMS][MAX_NAME_LEN]); //реверс карманов
void saveDiary(Player* player, char item_names[MAX_ITEMS][MAX_NAME_LEN], int day, int hour); //сохранить в файл
void boardOfQuests(Player* player, char item_names[MAX_ITEMS][MAX_NAME_LEN], int day); //доска объявлений
void updateWeight(Player* player); //пересчет веса и обновка статуса

#endif