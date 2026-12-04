#ifndef ENTITY_H
#define ENTITY_H

#include "player.h"

///перечисление типов объектов
//позволяет нам понимать куда мы хотим пойти
typedef enum {
    ENT_TREE,    // 0 дерево
    ENT_ROCK,    // 1 камень
    ENT_HEAL,    // 2 аптечка (+)
    ENT_MONSTER  // 3 монстр (M)
} EntityType;

///структура сущности из теории
////описывает любой объект на карте: его тип, координаты, здоровье и урон
typedef struct {
    EntityType type;  //тип объекта
    char symbol;      //как он выглядит на карте 
    int x, y;         ///координаты на карте
    int hp, max_hp;   ////текущее и максимальное здоровье/прочность
    int attack;       //урон (0 для деревьев и камней)
    int drop_item_id; ///ID предмета, который выпадет при уничтожении
    int is_alive;     ////1 - объект на карте, 0 - уничтожен
} Entity;

//прототипы функций для работы с сущностями
Entity* generateEntities(int count, int map_w, int map_h, int depth);
void freeEntities(Entity* entities);
int interactWithEntity(Player* player, Entity* entities, int count, int target_x, int target_y, char item_names[MAX_ITEMS][MAX_NAME_LEN], char* out_message);
void moveMonsters(Entity* entities, int count, Player* player, char** grid, int map_w, int map_h, char* out_message);
void drawEntities(char** grid, Entity* entities, int count);

#endif
