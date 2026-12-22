#pragma once
#include "all.h"

// squareの当たり判定に使用する座標・サイズ
#define SQUARE_MAX					(20)
#define SQUARE_SCALE_X				(1.0f)
#define SQUARE_SCALE_Y				(1.0f)
#define SQUARE_TEX_X					(640.0f)
#define SQUARE_TEX_Y					(640.0f)
#define SQUARE_PIVOT_X				(0.0f)
#define SQUARE_PIVOT_Y				(0.0f)

// rectangleの当たり判定に使用する座標・サイズ
#define RECTANGLE_MAX				(20)
#define RECTANGLE_SCALE_X			(1.0f)
#define RECTANGLE_SCALE_Y			(1.0f)
#define RECTANGLE_TEX_X				(640.0f)
#define RECTANGLE_TEX_Y				(32.0f)
#define RECTANGLE_PIVOT_X			(0.0f)
#define RECTANGLE_PIVOT_Y			(0.0f)

void rect_init();
void rect_update();
void rect_render();
void rect_deinit();

// 四角形の情報を取得する関数
void get_rect_info(const OBJ2D& obj, VECTOR2& pos, VECTOR2& size);
// プレイヤーと四角形の当たり判定
void player_vs_rect(const OBJ2D& obj);
// カーソルと四角形の当たり判定
void cursor_vs_rect(const OBJ2D& obj);
// ワイヤーと四角形の当たり判定
bool wire_vs_rect(const OBJ2D& obj, float x, float y);
// 2つの四角形が重なっているか判定
bool is_overlap(const OBJ2D& obj1, const OBJ2D& obj2);
// ブロックを配置できるか判定
bool block_check(const OBJ2D& block, int square_count, int rectangle_count);
// ブロックをランダムに配置する
void block_random_pos(OBJ2D& block, int square_count, int rectangle_count);

extern OBJ2D square[SQUARE_MAX];
extern OBJ2D rectangle[RECTANGLE_MAX];
