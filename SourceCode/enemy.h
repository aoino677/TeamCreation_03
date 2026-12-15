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

void player_vs_enemy();
void enemy_move();

extern float posX_enemy[ENEMY_MAX];
extern float posY_enemy[ENEMY_MAX];
extern float LengthX_enemy[ENEMY_MAX];
extern float LengthY_enemy[ENEMY_MAX];




