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

int interactWithEntity(Player* player, Entity* entities, int count,
    int target_x, int target_y,
    char item_names[MAX_ITEMS][MAX_NAME_LEN],
    char* out_message) {
    for (int i = 0; i < count; i++) {
        if (entities[i].is_alive && entities[i].x == target_x && entities[i].y == target_y) {

            if (entities[i].type == ENT_TREE || entities[i].type == ENT_ROCK) {
                entities[i].hp -= player->attack;
                sprintf(out_message, "Вы ударили %s на %d урона. Осталось: %d",
                    item_names[entities[i].drop_item_id], player->attack,
                    entities[i].hp > 0 ? entities[i].hp : 0);
                ///ЛАБА 7 обновляем максимальный нанесенный урон
                if (player->attack > player->stats.max_dmg_dealt) player->stats.max_dmg_dealt = player->attack;
                if (entities[i].hp <= 0) {
                    entities[i].is_alive = 0;
                    sprintf(out_message, "Вы разрушили объект и получили: %s!",
                        item_names[entities[i].drop_item_id]);
                    int placed = 0;
                    for (int j = 0; j < MAX_ITEMS; j++) {
                        if (player->backpack.slots[j] == 0) {
                            player->backpack.slots[j] = entities[i].drop_item_id;
                            updateWeight(player);
                            placed = 1;
                            break;
                        }
                    }
                    if (!placed) printf("Рюкзак полон!\n");
                    player->exp += 5;
                    player->stats.resources_gathered++; //// +1 ресурс
                }
            }
            else if (entities[i].type == ENT_HEAL) {
                entities[i].is_alive = 0;
                player->hp += 20; if (player->hp > player->max_hp) player->hp = player->max_hp;
                player->stamina += 10; if (player->stamina > player->max_stamina) player->stamina = player->max_stamina;
                strcpy(out_message, "Вы съели ягоды. +20 HP, +10 стамины.");
                player->stats.heals_collected++; ///+1 аптечка
            }
            else if (entities[i].type == ENT_MONSTER) {
                int dmg_to_mon = player->attack;
                if (dmg_to_mon < 1) dmg_to_mon = 1;
                entities[i].hp -= dmg_to_mon;
                if (dmg_to_mon > player->stats.max_dmg_dealt) player->stats.max_dmg_dealt = dmg_to_mon; ///ЛАБА 7
                if (entities[i].hp <= 0) {
                    entities[i].is_alive = 0;
                    player->gold += 10;
                    player->exp += 15;
                    sprintf(out_message, "Вы победили монстра! +10 золота.");
                }
                else {
                    int dmg_to_player = entities[i].attack - (player->defense / 2);
                    if (dmg_to_player < 1) dmg_to_player = 1;
                    player->hp -= dmg_to_player;
                    if (dmg_to_player > player->stats.max_dmg_taken) player->stats.max_dmg_taken = dmg_to_player; //ЛАБА 7
                    sprintf(out_message, "Вы нанесли %d урона. Монстр ответил на %d!",
                        dmg_to_mon, dmg_to_player);
                }
            }
            return 1;
        }
    }
    return 0;
}

void moveMonsters(Entity* entities, int count, Player* player, char** grid, int map_w, int map_h, char* out_message) {
    for (int i = 0; i < count; i++) {
        if (entities[i].is_alive && entities[i].type == ENT_MONSTER) {
            int dir = rand() % 4;
            int nx = entities[i].x, ny = entities[i].y;
            if (dir == 0) ny--; else if (dir == 1) ny++;
            else if (dir == 2) nx--; else nx++;

            if (nx == player->x && ny == player->y) {
                int dmg = entities[i].attack - (player->defense / 2);
                if (dmg < 1) dmg = 1;
                player->hp -= dmg;
                if (dmg > player->stats.max_dmg_taken) player->stats.max_dmg_taken = dmg; //ЛАБА 7
                sprintf(out_message, "Монстр напал на вас! Вы потеряли %d HP.", dmg);
                continue;
            }

            if (nx > 0 && nx < map_w - 1 && ny > 0 && ny < map_h - 1) {
                int occupied = 0;
                for (int j = 0; j < count; j++) {
                    if (entities[j].is_alive && entities[j].x == nx && entities[j].y == ny) occupied = 1;
                }
                if (!occupied) { entities[i].x = nx; entities[i].y = ny; }
            }
        }
    }
}