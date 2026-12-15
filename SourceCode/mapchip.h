#pragma once
#include "all.h"

// squareの当たり判定に使用する座標・サイズ
#define SQUARE_SCALE_X				(1.0f)
#define SQUARE_SCALE_Y				(1.0f)
#define SQUARE_TEX_X					(640)
#define SQUARE_TEX_Y					(640)
#define SQUARE_PIVOT_X				(0)
#define SQUARE_PIVOT_Y				(0)

// rectangleの当たり判定に使用する座標・サイズ
#define RECTANGLE_SCALE_X				(1.0f)
#define RECTANGLE_SCALE_Y				(1.0f)
#define RECTANGLE_TEX_X					(640)
#define RECTANGLE_TEX_Y					(32)
#define RECTANGLE_PIVOT_X				(0)
#define RECTANGLE_PIVOT_Y				(0)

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

extern OBJ2D square;
extern OBJ2D rectangle;
