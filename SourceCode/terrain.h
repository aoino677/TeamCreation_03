#pragma once
#include "all.h"

#define TERRAIN_SCREEN_W            (1920.0f)
#define TERRAIN_SCREEN_H             (1080.0f)

#define TERRAIN_BASE_Y              (750.0f)         // 基本の地面の高さ
#define TERRAIN_WIDTH              (600.0f)         // 地形1つの横幅
#define TERRAIN_BOTTOM           (1080.0f)       // 地形の下端
#define TERRAIN_HOLE_WIDTH     (150.0f)         // 穴の横幅

#define TERRAIN_SPEED               (8.0f)           // 地形のスクロール速度
#define TERRAIN_MAX                 (5)              // 地形の数
#define TERRAIN_SAMPLE_COUNT  (1)              // 地形1つあたりの分割数
#define TERRAIN_NO_GROUND      (-1.0f)         // 地面がないことを表す値

// 地形の種類
enum TERRAIN_TYPE
{
    TERRAIN_FLAT,       // 平地
    TERRAIN_SLOPE,      // 坂道
    //TERRAIN_STAIRS,     // 階段
    //TERRAIN_HOLE,       // 穴
    TERRAIN_TYPE_MAX
};


// 地形データ
struct TERRAIN_DATA
{
    float x;    // 地形の描画位置
    TERRAIN_TYPE type;  // 地形の種類

    // 地形の高さデータ
    float height[TERRAIN_SAMPLE_COUNT + 1];

    float holeStart;  // 穴の開始位置
    float holeEnd;    // 穴の終了位置
};


void terrain_init();
void terrain_update();
void terrain_render();
void terrain_deinit();

// 指定したX座標の地面の高さを取得
float terrain_get_height(float x);