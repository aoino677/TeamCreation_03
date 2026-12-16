#include "cursor.h"
#include "camera.h"
#include "enemy.h"
#include "player.h"

Sprite* sprCursor = nullptr;
OBJ2D cursor;

// 状態
int cursor_state = 0;
int cursor_timer = 0;

// マウス位置
float cursor_posX = 0.0f;
float cursor_posY = 0.0f;

// フック状態
bool is_hooked = false;
int hook_enemy_idx = -1;

void cursor_init()
{
    cursor_state = 0;
    cursor_timer = 0;
    cursor_posX = 0.0f;
    cursor_posY = 0.0f;

    is_hooked = false;
    hook_enemy_idx = -1;
}

void cursor_update()
{
    switch (cursor_state)
    {
    case 0:
        // 画像読み込み
        sprCursor = sprite_load(L"./Data/Images/cursor.png");

        cursor_state++;
    case 1:
        cursor = {};
        cursor.pos = { 100.0f, 0.0f };
        cursor.scale = { CURSOL_SCALE,CURSOL_SCALE };
        cursor.texPos = { 0.0f,0.0f };
        cursor.texSize = { CURSOL_TEX_W,CURSOL_TEX_H };
        cursor.pivot = { CURSOL_PIVOT_X,CURSOL_PIVOT_Y };
        cursor.color = { 1.0f, 0.0f, 0.0f, 1.0f };
        cursor_state++;

        // わざとbreakしない

    case 2:
    {
        // 移動前の座標を保存
        cursor.old_pos = cursor.pos;

        // マウスの位置を取得
        cursor_posX = (float)getCursorPosX();
        cursor_posY = (float)getCursorPosY();

        // 画面座標からワールド座標に変換
        VECTOR2 mouse_pos =
        {
            cursor_posX + camera.x + (cursor.texSize.x / 2.0f - cursor.pivot.x) * fabsf(cursor.scale.x),
            cursor_posY + camera.y + (cursor.texSize.y / 2.0f - cursor.pivot.y) * fabsf(cursor.scale.y)
        };

        // クリックしていない場合
        if (!(STATE(0) & PAD_START))
        {
            is_hooked = false;
            hook_enemy_idx = -1;

            cursor.pos = mouse_pos;
        }
        else
        {
            // まだフックしていない場合
            if (!is_hooked)
            {
                // 敵との当たり判定
                if (player_vs_enemy(check_x, check_y, hit_enemy_idx))
                {
                    // 対象の敵を記録
                    hook_enemy_idx = hit_enemy_idx;
                    is_hooked = true;
                }
                else
                {
                    // フックしていない場合は移動しない
                    cursor.pos = cursor.old_pos;
                }
            }

            // フック中の場合
            if (is_hooked)
            {
                // 記録した敵の位置にカーソルを固定
                cursor.pos.x = enemy[hook_enemy_idx].pos.x + 20;
                cursor.pos.y = enemy[hook_enemy_idx].pos.y + 50;
            }
        }
        break;
    }
    }
}

void cursor_render()
{
    if (cursor_state != 2 || sprCursor == nullptr)
    {
        return;
    }

    sprite_render(
        sprCursor,
        cursor.pos.x - camera.x,
        cursor.pos.y - camera.y,
        cursor.scale.x, cursor.scale.y,
        cursor.texPos.x, cursor.texPos.y,
        cursor.texSize.x, cursor.texSize.y,
        cursor.pivot.x, cursor.pivot.y,
        ToRadian(0),
        cursor.color.x, cursor.color.y, cursor.color.z, cursor.color.w
    );
}

void cursor_deinit()
{
    safe_delete(sprCursor);
}
