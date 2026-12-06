#pragma once

#include "all.h"

#define BEAM_WIDTH           (30.0f)     //ビームの横幅
#define BEAM_HEIGHT          (1080.0f)   //ビームの縦幅
#define PLAYER_HIT_HALF_W    (32.0f)     //プレイヤーの当たり判定の横半幅
#define ENEMY_START_X        (100.0f)    //初期X座標
#define CHASE_ENEMY_SPEED    (23.0f)     //チェイスエネミーのスピード
#define CHASE_ENEMY_MIN_X    (-200.0f)   //最小X座標
#define CHASE_ENEMY_MAX_X    (300.0f)    //最小X座標

extern OBJ2D chase_enemy;

void chase_enemy_init();
void chase_enemy_deinit();
void chase_enemy_update();
void chase_enemy_render();

void chase_enemy_move();
bool chase_enemy_hit();