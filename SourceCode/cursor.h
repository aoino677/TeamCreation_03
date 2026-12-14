#pragma once

#include "all.h"
// カーソルの画像の定数
#define CURSOL_TEX_W			(64.0f)		// プレイヤーの画像1つの幅
#define CURSOL_TEX_H			(64.0f)		// プレイヤーの画像1つの高さ
#define CURSOL_PIVOT_X		(32.0f)    // プレイヤーの横方向の中心
#define CURSOL_PIVOT_Y      (32.0f)		// プレイヤーの縦方向の下端
#define CURSOL_SCALE			(1.0f)		// プレイヤーのスケール

void cursor_init();
void cursor_update();
void cursor_render();
void cursor_deinit();

extern float cursor_posX;
extern float cursor_posY;

extern OBJ2D cursor;

