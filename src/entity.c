#define _CRT_SECURE_NO_WARNINGS //дипсик сказал надо чтоб ошибок не было
/////////////////////////////////6 ЛАБА/////////////////////////////////////////
#include "entity.h"

Entity* generateEntities(int count, int map_w, int map_h, int depth) {
    Entity* ents = (Entity*)malloc(count * sizeof(Entity));
    for (int i = 0; i < count; i++) {
        ents[i].x = 1 + rand() % (map_w - 2);
        ents[i].y = 1 + rand() % (map_h - 2);
        ents[i].is_alive = 1;

        int type = rand() % 100;
        if (type < 40) ents[i].type = ENT_TREE;
        else if (type < 70) ents[i].type = ENT_ROCK;
        else if (type < 85) ents[i].type = ENT_HEAL;
        else ents[i].type = ENT_MONSTER;

        if (ents[i].type == ENT_TREE) {
            ents[i].symbol = 'T'; ents[i].hp = 10 + depth * 2; ents[i].attack = 0; ents[i].drop_item_id = 1;
        }
        else if (ents[i].type == ENT_ROCK) {
            ents[i].symbol = 'R'; ents[i].hp = 20 + depth * 3; ents[i].attack = 0; ents[i].drop_item_id = 2;
        }
        else if (ents[i].type == ENT_HEAL) {
            ents[i].symbol = '+'; ents[i].hp = 1; ents[i].attack = 0;
        }
        else {
            ents[i].symbol = 'M'; ents[i].hp = 15 + depth * 5; ents[i].attack = 3 + depth * 1; ents[i].drop_item_id = 8;
        }
        ents[i].max_hp = ents[i].hp;
    }
    return ents;
}

void freeEntities(Entity* entities) {
    if (entities) {
        printf("Память массива сущностей по адресу %p освобождена\n", (void*)entities);
        free(entities);
    }
}

void drawEntities(char** grid, Entity* entities, int count) {
    for (int i = 0; i < count; i++) {
        if (entities[i].is_alive && grid[entities[i].y][entities[i].x] != '@') {
            grid[entities[i].y][entities[i].x] = entities[i].symbol;
        }
    }
}