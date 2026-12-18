#define _CRT_SECURE_NO_WARNINGS
#include "save.h"

////ЛАБА 7 текстовая сериализация (fprintf/fscanf)
int saveGameText(Player* player, int day, int hour, const char* filename) {
    FILE* f = NULL;
    if (fopen_s(&f, filename, "w") != 0 || !f) return 0;

    fprintf(f, "%s\n", player->name);
    fprintf(f, "%d %d %d %d %d %d %d %d %d\n",
        player->hp, player->max_hp, player->stamina, player->max_stamina,
        player->gold, player->attack, player->defense, player->exp, player->backpack.max_weight);
    fprintf(f, "%d %d %d %d %d\n",
        player->stats.total_steps, player->stats.resources_gathered, player->stats.heals_collected,
        player->stats.monsters_killed, player->stats.max_floor);
    fprintf(f, "%d %d %.2f %.2f\n",
        player->stats.max_dmg_dealt, player->stats.max_dmg_taken,
        player->stats.fastest_floor_sec, player->stats.total_time_sec);
    fprintf(f, "%d %d\n", day, hour);
    for (int i = 0; i < MAX_ITEMS; i++) fprintf(f, "%d ", player->backpack.slots[i]);
    fprintf(f, "\n");
    fclose(f);
    return 1;
}

int loadGameText(Player** player, int* day, int* hour, const char* filename) {
    FILE* f = NULL;
    if (fopen_s(&f, filename, "r") != 0 || !f) return 0;

    Player* p = (Player*)malloc(sizeof(Player));
    if (!p) { fclose(f); return 0; }

    fgets(p->name, MAX_NAME_LEN, f);
    p->name[strcspn(p->name, "\r\n")] = '\0';

    fscanf_s(f, "%d %d %d %d %d %d %d %d %d",
        &p->hp, &p->max_hp, &p->stamina, &p->max_stamina,
        &p->gold, &p->attack, &p->defense, &p->exp, &p->backpack.max_weight);
    fscanf_s(f, "%d %d %d %d %d",
        &p->stats.total_steps, &p->stats.resources_gathered, &p->stats.heals_collected,
        &p->stats.monsters_killed, &p->stats.max_floor);
    fscanf_s(f, "%d %d %lf %lf",
        &p->stats.max_dmg_dealt, &p->stats.max_dmg_taken,
        &p->stats.fastest_floor_sec, &p->stats.total_time_sec);
    fscanf_s(f, "%d %d", day, hour);
    for (int i = 0; i < MAX_ITEMS; i++) fscanf_s(f, "%d", &p->backpack.slots[i]);

    updateWeight(p);
    fclose(f);
    *player = p;
    return 1;
}

/////ВАРИАНТ 9 бинарная сериализация (fwrite/fread)/////////
int saveGameBinary(Player* player, int day, int hour, const char* filename) {
    FILE* f = NULL;
    if (fopen_s(&f, filename, "wb") != 0 || !f) return 0;

    //пишем структуру целиком (указателей внутри нет — безопасно)
    fwrite(player, sizeof(Player), 1, f);
    fwrite(&day, sizeof(int), 1, f);
    fwrite(&hour, sizeof(int), 1, f);

    fclose(f);
    return 1;
}

int loadGameBinary(Player** player, int* day, int* hour, const char* filename) {
    FILE* f = NULL;
    if (fopen_s(&f, filename, "rb") != 0 || !f) return 0;
    //выделяем память под персонажа
    Player* p = (Player*)malloc(sizeof(Player));
    if (!p) { fclose(f); return 0; }

    if (fread(p, sizeof(Player), 1, f) != 1) { free(p); fclose(f); return 0; }
   ///читаем день и час
    fread(day, sizeof(int), 1, f);
    fread(hour, sizeof(int), 1, f);

    updateWeight(p); //пересчитываем вес
    fclose(f);
    *player = p; //возращаем указатель наружу
    return 1;
}