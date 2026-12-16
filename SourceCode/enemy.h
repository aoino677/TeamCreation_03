#pragma once

#include "all.h"

#define ENEMY_SPEED  3
#define ENEMY_MAX  5

extern OBJ2D enemy[ENEMY_MAX];

#define ENEMY_TYPE_SOLDIER 0


void enemy_init();
void enemy_deinit();
void enemy_update();
void enemy_render();

bool player_vs_enemy(float x, float y, int& hit_idx);
void enemy_move();




