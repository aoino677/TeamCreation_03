#pragma once

#include "all.h"

//移動範囲の制限
#define PLAYER_MIN_X			(100.0f)           //最大X座標
#define PLAYER_MAX_X			(1400.0f)          //最小X座標

//アクセル・ブレーキ
#define PLAYER_ACCEL            (0.05f)            //加速度
#define PLAYER_MAX_SPEED        (40.0f)            //最大スピード
#define PLAYER_MIN_SPEED        (10.0f)             //最小スピード      
#define PLAYER_BREAK_RATE       (0.90f)       
#define PLAYER_STOP_EPSILON     (0.05f)

//ジャンプ
#define PLAYER_JUMP_SPEED       (5.0f)             //ジャンプスピード
#define GROUND_Y                (500.0f)           //地面
#define JUMP_POWER              (-20.0f)           //ジャンプパワー
#define GRAVITY                 (0.8f)             //重力
#define FULL_CIRCLE             (ToRadian(360.0f)) //1回転

extern OBJ2D player;

void player_init();
void player_deinit();
void player_update();
void player_render();

void player_move();
void player_jump();
void player_parry();
void player_speed_render();