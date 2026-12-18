#pragma once

#include "all.h"
#include "background.h"

#define PLAYER_SCALE            (1.0f)          //プレイヤーのスケール
#define PLAYER_TEX_W            (128.0f)        //プレイヤーの画像1つの幅
#define PLAYER_TEX_H            (128.0f)        //プレイヤーの画像1つの高さw
#define PLAYER_PIVOT_X          (64.0f)         //プレイヤーの横方向の中心
#define PLAYER_PIVOT_Y          (64.0f)         //プレイヤーの縦方向の下端

//移動
#define PLYER_ACCEL             (0.8)
#define PLYER_START_SPEED       (3.0f)
#define PLYER_MAX_SPEED         (25.0f)

//フック
#define WIRE_MAX_LENGTH         (1500.0f)
#define WIRE_ACCEL              (30.0f)
#define WIRE_START_SPEED        (5.0f)
#define WIRE_MAX_SPEED          (150.0f)

//ジャンプ
#define PLAYER_JUMP_SPEED       (5.0f)             //ジャンプスピード
#define GROUND_Y                (BACKGROUND_TEX_Y)          //地面
#define JUMP_POWER              (-20.0f)           //ジャンプパワー
#define GRAVITY                 (0.8f)             //重力
#define FULL_CIRCLE             (ToRadian(360.0f)) //1回転

//アニメーション

enum 
{
	PLAYER_IDLE=0,
	PLAYER_IDLE_MAIN,
	PLAYER_RUN,
	PLAYER_RUN_MAIN,
	PLAYER_JUMP,
	PLAYER_JUMP_MAIN,
	PLAYER_WIRE,
	PLAYER_WIRE_MAIN
};


#define PLAYER_IDLE             (0)
#define PLAYER_IDLE_MAIN        (1)
#define PLAYER_RUN              (2)
#define PLAYER_RUN_MAIN         (3)
#define PLAYER_JUMP             (4)
#define PLAYER_JUMP_MAIN        (5)
#define PLAYER_WIRE             (6)
#define PLAYER_WIRE_MAIN        (7)


extern bool is_jumping;
extern OBJ2D player;
extern bool wire_dash;
extern bool is_hooking;
extern float player_wire_moveSpeed;
extern float player_wire_jumpSpeed;
extern float wire_start_speed;
extern float wire_speed;
extern bool hit;            
extern bool hit_enemy;  
extern int hit_enemy_idx;
extern float check_x;
extern float check_y;

void player_init();
void player_deinit();
void player_update();
void player_render();

void player_move();
void player_jump();
void player_wire();
void player_act();
