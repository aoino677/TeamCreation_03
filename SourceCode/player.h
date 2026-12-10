#pragma once

#include "all.h"

//移動
#define PLYER_ACCEL             (0.8)
#define PLYER_START_SPEED       (3.0f)
#define PLYER_MAX_SPEED         (25.0f)

//フック
#define WIRE_ACCEL              (2.5f)
#define WIRE_START_SPEED        (5.0f)
#define WIRE_MAX_SPEED          (25.0f)

//ジャンプ
#define PLAYER_JUMP_SPEED       (5.0f)             //ジャンプスピード
#define GROUND_Y                (1000.0f)          //地面
#define JUMP_POWER              (-20.0f)           //ジャンプパワー
#define GRAVITY                 (0.8f)             //重力
#define FULL_CIRCLE             (ToRadian(360.0f)) //1回転

//アニメーション
#define PLAYER_IDLE             (0)
#define PLAYER_IDLE_MAIN        (1)
#define PLAYER_RUN              (2)
#define PLAYER_RUN_MAIN         (3)
#define PLAYER_JUMP             (4)
#define PLAYER_JUMP_MAIN        (5)
#define PLAYER_WIRE             (6)
#define PLAYER_WIRE_MAIN        (7)



extern OBJ2D player;

void player_init();
void player_deinit();
void player_update();
void player_render();

void player_move();
void player_jump();
void player_wire();
void player_act();
