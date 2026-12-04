#pragma once

#include "all.h"

//移動範囲の制限
#define PLAYER_MIN_X			(100.0f)
#define PLAYER_MAX_X			(1400.0f)

//アクセル・ブレーキ
#define PLAYER_ACCEL            (3.0f)
#define PLAYER_MAX_SPEED        (15.0f)
#define PLAYER_BREAK_RATE       (0.90f)
#define PLAYER_STOP_EPSILON     (0.05f)

//ジャンプ
#define PLAYER_JUMP_SPEED       (5.0f)
#define GROUND_Y                (650.0f)
#define JUMP_POWER              (-20.0f)
#define GRAVITY                 (0.8f)

extern OBJ2D player;

void player_init();
void player_deinit();
void player_update();
void player_render();

void player_move();
void player_jump();
