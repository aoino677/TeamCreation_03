#pragma once

#include "all.h"

#define ENEMY_SPEED  3

extern OBJ2D enemy;

void enemy_init();
void enemy_deinit();
void enemy_update();
void enemy_render();

void enemy_move();


