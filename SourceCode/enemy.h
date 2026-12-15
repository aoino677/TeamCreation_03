#pragma once

#include "all.h"

#define ENEMY_SPEED  3
#define ENEMY_MAX  2

extern OBJ2D enemy;

#define ENEMY_TYPE_SOLDIER 0


void enemy_init();
void enemy_deinit();
void enemy_update();
void enemy_render();

void player_vs_enemy();
void enemy_move();

extern float posX_enemy;
extern float posY_enemy;
extern float LengthX_enemy;
extern float LengthY_enemy;




