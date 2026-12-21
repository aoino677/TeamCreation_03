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

void get_enemy_status_by_difficulty(int type, int& hp, float& speed, int& attack);
bool player_vs_enemy(float x, float y, int& hit_idx);
bool player_vs_enemy_box(const OBJ2D& pl, float halfW, 
	                     float halfH, int& hit_idx);//プレイヤーと敵の四角当たり判定
void enemy_damage(int idx, int damage);// 指定した敵にダメージを与える
void enemy_move();





