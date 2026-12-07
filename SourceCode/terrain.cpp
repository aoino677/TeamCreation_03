#include "terrain.h"
#include "player.h"
#include <stdlib.h>

TERRAIN_DATA terrain[TERRAIN_MAX];

// 地形の高さを作成
void terrain_create(TERRAIN_DATA* data, float startY)
{
    // 地形の種類をランダムに決定
    data->type = static_cast<TERRAIN_TYPE>(rand() % TERRAIN_TYPE_MAX);
    data->holeStart = (TERRAIN_WIDTH - TERRAIN_HOLE_WIDTH) / 2.0f;
    data->holeEnd = data->holeStart + TERRAIN_HOLE_WIDTH;

    // 地形の終了地点の高さ
    float endY = startY;

    // 坂道・階段の場合
    if (data->type == TERRAIN_SLOPE) 
       // || data->type == TERRAIN_STAIRS)
    {
        // 上り坂か下り坂かをランダムに決定
        if (rand() % 2 == 0)
        {
            endY = startY - 150.0f;
        }
        else
        {
            endY = startY + 150.0f;
        }

        // 高さの範囲を制限
        if (endY < 450.0f)
        {
            endY = 450.0f;
        }

        if (endY > 1050.0f)
        {
            endY = 1050.0f;
        }
    }


    // 地形の高さを作成
    for (int i = 0; i <= TERRAIN_SAMPLE_COUNT; i++)
    {
        // 0.0 ～ 1.0
        float t = (float)i / TERRAIN_SAMPLE_COUNT;

        // 基本の高さ
        float y = startY;

        switch (data->type)
        {
            // 平地
        case TERRAIN_FLAT:

            y = startY;
            
            break;
            // 坂道
        case TERRAIN_SLOPE:
            // 始点から終点まで直線的に変化
            y = startY + (endY - startY) * t;
           
            break;
        //    // 階段
        //case TERRAIN_STAIRS:
        //{
        //    // 4段階に分割
        //    int step = (int)(t * 4.0f);

        //    if (step > 3)
        //    {
        //        step = 3;
        //    }

        //    // 段差の高さを計算
        //    y = startY + (endY - startY) * step / 4.0f;

        //    // 最後の地点
        //    if (i == TERRAIN_SAMPLE_COUNT)
        //    {
        //        y = endY;
        //    }

        //    break;
        //}
        //// 穴
        //case TERRAIN_HOLE:

        //    // 高さは維持するが、描画しない
        //    y = startY;

        //    break;
        }
        // 高さを保存
        data->height[i] = y;
    }
}

void terrain_init()
{
    // 最初の地形の高さ
    float startY = TERRAIN_BASE_Y;
    // 地形を初期配置
    for (int i = 0; i < TERRAIN_MAX; i++)
    {
        terrain[i].x = i * TERRAIN_WIDTH;

        // 地形を作成
        terrain_create(&terrain[i], startY);

        // 次の地形に高さを引き継ぐ
        startY = terrain[i].height[TERRAIN_SAMPLE_COUNT];
    }
}

void terrain_update()
{
    // 全ての地形を左に移動
    for (int i = 0; i < TERRAIN_MAX; i++)
    {
        terrain[i].x -= player.moveSpeed * 2;
    }

    // 画面外に出た地形を再利用
    for (int i = 0; i < TERRAIN_MAX; i++)
    {
        if (terrain[i].x + TERRAIN_WIDTH < 0.0f)
        {
            // 一番右にある地形の位置を探す
            float rightX = terrain[0].x;
            int rightIndex = 0;

            for (int j = 1; j < TERRAIN_MAX; j++)
            {
                if (terrain[j].x > rightX)
                {
                    rightX = terrain[j].x;
                    rightIndex = j;
                }
            }
            // 一番右に配置
            terrain[i].x = rightX + TERRAIN_WIDTH;

            // 一番右の地形の高さを引き継ぐ
            float startY = terrain[rightIndex].height[TERRAIN_SAMPLE_COUNT];

            // 新しい地形を作成
            terrain_create(&terrain[i], startY);
        }
    }
    float groundY = terrain_get_height(player.pos.x);
    player.pos.y = groundY - 64;
    
}

void terrain_render()
{
    // 地形の色
    VECTOR4 terrainColor = VECTOR4(0.12f, 0.18f, 0.25f, 1.0f);

    // 地形の線の色
    VECTOR4 lineColor = VECTOR4(0.1f, 0.9f, 1.0f, 1.0f);

    for (int i = 0; i < TERRAIN_MAX; i++)
    {
        // 地形の分割部分を描画
        for (int j = 0; j < TERRAIN_SAMPLE_COUNT; j++)
        {
            VECTOR2 v[4];
            float leftX = terrain[i].x + TERRAIN_WIDTH * j / TERRAIN_SAMPLE_COUNT;            // 左側の座標
            float rightX = terrain[i].x + TERRAIN_WIDTH * (j + 1) / TERRAIN_SAMPLE_COUNT;   // 右側の座標
            float leftY = terrain[i].height[j];             // 左側の高さ
            float rightY = terrain[i].height[j + 1];      // 右側の高さ

            //// 穴の範囲なら描画しない
            //if (terrain[i].type == TERRAIN_HOLE)
            //{
            //    float holeLeft = terrain[i].x + terrain[i].holeStart;
            //    float holeRight = terrain[i].x + terrain[i].holeEnd;

            //    if (rightX > holeLeft && leftX < holeRight)
            //        continue;
            //}
            //// 階段の場合
            //if (terrain[i].type == TERRAIN_STAIRS)
            //{
            //    // この区間は水平にする
            //    rightY = leftY;
            //}

            // 四角形の頂点
            v[0] = VECTOR2(leftX, leftY);
            v[1] = VECTOR2(rightX, rightY);
            v[2] = VECTOR2(rightX, TERRAIN_BOTTOM);
            v[3] = VECTOR2(leftX, TERRAIN_BOTTOM);

            primitive::quad(v, terrainColor);
            primitive::line(v[0], v[1], lineColor, 4.0f);
          
           

            //// 階段の段差を描画
            //if (terrain[i].type == TERRAIN_STAIRS)
            //{
            //    float nextY = terrain[i].height[j + 1];

            //    if (leftY != nextY)
            //    {
            //        primitive::line(
            //            VECTOR2(rightX, leftY),
            //            VECTOR2(rightX, nextY),
            //            lineColor,
            //            4.0f
            //        );
            //    }
            //}
        }
    }
}

// 地面の高さを取得
float terrain_get_height(float x)
{
    for (int i = 0; i < TERRAIN_MAX; i++)
    {
        // 地形の範囲内か確認
        if (x >= terrain[i].x &&
            x <= terrain[i].x + TERRAIN_WIDTH)
        {
            //// 穴なら地面が存在しない
            //if (terrain[i].type == TERRAIN_HOLE)
            //{
            //    float localX = x - terrain[i].x;

            //    if (localX >= terrain[i].holeStart &&
            //        localX <= terrain[i].holeEnd)
            //    {
            //        return TERRAIN_NO_GROUND;
            //    }
            //}

            // 地形内の相対位置
            float localX = x - terrain[i].x;

            // 分割部分を求める
            float sectionWidth = TERRAIN_WIDTH / TERRAIN_SAMPLE_COUNT;

            int index = (int)(localX / sectionWidth);

            // 範囲外対策
            if (index >= TERRAIN_SAMPLE_COUNT)
            {
                index = TERRAIN_SAMPLE_COUNT - 1;
            }

            if (index < 0)
            {
                index = 0;
            }

            //// 階段の場合は段差をそのまま返す
            //if (terrain[i].type == TERRAIN_STAIRS)
            //{
            //    return terrain[i].height[index];
            //}

            // 2点間の割合
            float t = (localX - index * sectionWidth) / sectionWidth;

            // 高さを補間
            float y = terrain[i].height[index] * (1.0f - t) + terrain[i].height[index + 1] * t;

            return y;
        }
    }
    // 地形が見つからない場合
    return TERRAIN_NO_GROUND;
}

void terrain_deinit()
{
}