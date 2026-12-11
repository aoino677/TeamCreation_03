#pragma once

#include "all.h"

#define ENEMY_SPEED  3

extern OBJ2D enemy;

#define ENEMY_TYPE_SOLDIER 0


void enemy_init();
void enemy_deinit();
void enemy_update();
void enemy_render();




