#include "mapchip.h"
#include "collision2D.h"
#include "player.h"
#include "camera.h"
#include "cursor.h"
#include "enemy.h"
#include "background.h"

OBJ2D square[SQUARE_MAX];
Sprite* sprsquare;

OBJ2D rectangle[RECTANGLE_MAX];
Sprite* sprrectangle;

int square_state;
int square_timer;

void rect_init()
{
	square_state = 0;
	square_timer = 0;

}

// 四角形の情報を取得する関数
void get_rect_info(const OBJ2D& obj, VECTOR2& pos, VECTOR2& size)
{
	// 左上の座標を計算
	pos = obj.pos - VECTOR2{
        obj.pivot.x * fabsf(obj.scale.x),
        obj.pivot.y * fabsf(obj.scale.y)
	};
	// サイズを計算
	size = VECTOR2{
		obj.texSize.x * fabsf(obj.scale.x),
		obj.texSize.y * fabsf(obj.scale.y)
	};
}



void rect_update()
{
	switch (square_state)
	{
	case 0:
		sprsquare = sprite_load(L"Data/Images/square.png");
		sprrectangle  = sprite_load(L"Data/Images/rectangle.png");

		square_state++;
		break;
    case 1:
        // 正方形の初期設定
        for (int i = 0; i < SQUARE_MAX; ++i)
        {
            square[i] = {};
            square[i].scale      = { SQUARE_SCALE_X, SQUARE_SCALE_Y };
            square[i].texSize   = { SQUARE_TEX_X, SQUARE_TEX_Y };
            square[i].pivot     = { SQUARE_PIVOT_X, SQUARE_PIVOT_Y };
            square[i].color     = { 1, 1, 1, 1 };
        }

        // 長方形の初期設定
        for (int i = 0; i < RECTANGLE_MAX; ++i)
        {
            rectangle[i] = {};

            rectangle[i].scale      = { RECTANGLE_SCALE_X, RECTANGLE_SCALE_Y };
            rectangle[i].texSize    = { RECTANGLE_TEX_X, RECTANGLE_TEX_Y };
            rectangle[i].pivot      = { RECTANGLE_PIVOT_X, RECTANGLE_PIVOT_Y };
            rectangle[i].color      = { 1, 1, 1, 1 };
        }

        // 正方形をランダム配置
        for (int i = 0; i < SQUARE_MAX; i++)
        {
            block_random_pos(square[i], i, 0);
        }

        // 長方形をランダム配置
        for (int i = 0; i < RECTANGLE_MAX; i++)
        {
            block_random_pos(rectangle[i], SQUARE_MAX, i);
        }

        square_state++;
        break;
	case 2:
        // 当たり判定の処理
        for (int i = 0; i < SQUARE_MAX; ++i)
        {
            player_vs_rect(square[i]);
            cursor_vs_rect(square[i]);
        }
        for (int i = 0; i < RECTANGLE_MAX; ++i)
        {
            cursor_vs_rect(rectangle[i]);
            player_vs_rect(rectangle[i]);
        }
		
		break;
	}
}
//--------------------------------------------------------------
// 四角形の描画
//--------------------------------------------------------------
void rect_render()
{
	//正方形の描画
    for (int i = 0; i < SQUARE_MAX; ++i)
    {
        sprite_render(
            sprsquare,
            square[i].pos.x - camera.x, square[i].pos.y - camera.y,
            square[i].scale.x, square[i].scale.y,
            0, 0,
            square[i].texSize.x, square[i].texSize.y,
            square[i].pivot.x, square[i].pivot.y,
            ToRadian(0),
            square[i].color.x, square[i].color.y, square[i].color.z, square[i].color.w
        );
    }
    // 長方形の描画
    for (int i = 0; i < RECTANGLE_MAX; ++i)
    {
        sprite_render(
            sprrectangle,
            rectangle[i].pos.x - camera.x, rectangle[i].pos.y - camera.y,
            rectangle[i].scale.x, rectangle[i].scale.y,
            0, 0,
            rectangle[i].texSize.x, rectangle[i].texSize.y,
            rectangle[i].pivot.x, rectangle[i].pivot.y,
            ToRadian(0),
            rectangle[i].color.x, rectangle[i].color.y, rectangle[i].color.z, rectangle[i].color.w
        );
    }
	
}

void rect_deinit()
{
	safe_delete(sprsquare);
	safe_delete(sprrectangle);
}

// プレイヤーと四角形の当たり判定
void player_vs_rect(const OBJ2D& obj)
{
    VECTOR2 rectPos;
    VECTOR2 rectSize;
    VECTOR2 playerLeftUp;
    VECTOR2 playerLength;

    // 判定する四角形の左上座標とサイズを取得
    get_rect_info(obj, rectPos, rectSize);

    // プレイヤーの左上座標を計算
    // 中心座標からpivot（基準点）を引いて求める
    playerLeftUp = player.pos - VECTOR2{
        player.pivot.x * fabsf(player.scale.x),
        player.pivot.y * fabsf(player.scale.y)
    };

    // プレイヤーの横幅と高さを計算
    // テクスチャサイズにスケールを掛けて実際の大きさを求める
    playerLength = {
        player.texSize.x * fabsf(player.scale.x),
        player.texSize.y * fabsf(player.scale.y)
    };

    // プレイヤーと四角形が重なっているか判定
    if (Collision2D::rect_vs_rect(
        rectPos,
        rectSize,
        playerLeftUp,
        playerLength))
    {
        // 床に当たった場合
        if (((player.jumpSpeed > 0.0f) ||
            (is_hooking && player_wire_jumpSpeed > 0.0f)) &&
            player.pos.y < rectPos.y + playerLength.y / 2)
        {
            // プレイヤーを床の上に移動させる
            player.pos.y = rectPos.y - playerLength.y / 2;

            // 落下速度と回転をリセット
            player.jumpSpeed = 0.0f;
            player.angle = 0.0f;
            is_jumping = false;

            // ワイヤー使用中ならワイヤーの落下速度もリセット
            if (is_hooking)
            {
                player_wire_jumpSpeed = 0.0f;
                wire_speed = wire_start_speed;
                wire_dash = false;
            }
        }
        // 天井に当たった場合
        else if (((player.jumpSpeed < 0.0f) ||
            (is_hooking && player_wire_jumpSpeed < 0.0f)) &&
            player.pos.y > rectPos.y + rectSize.y - playerLength.y / 2)
        {
            // プレイヤーを天井の下に移動させる
            player.pos.y = rectPos.y + rectSize.y + playerLength.y / 2;

            // 上昇速度をリセット
            player.jumpSpeed = 0.0f;

            // ワイヤー使用中ならワイヤーの速度もリセット
            if (is_hooking)
            {
                player_wire_jumpSpeed = 0.0f;
                wire_speed = wire_start_speed;
                wire_dash = false;
            }
        }
        // 右側の壁に当たった場合
        else if (((player.moveSpeed > 0.0f) ||
            (is_hooking && player_wire_moveSpeed > 0.0f)) &&
            playerLeftUp.y + playerLength.y > rectPos.y &&
            playerLeftUp.y < rectPos.y + rectSize.y)
        {
            // プレイヤーを壁の左側に移動させる
            player.pos.x = rectPos.x - playerLength.x
                + player.pivot.x * fabsf(player.scale.x);

            // 横方向の移動速度をリセット
            player.moveSpeed = 0.0f;

            // ワイヤー使用中ならワイヤーの移動速度もリセット
            if (is_hooking)
            {
                player_wire_moveSpeed = 0.0f;
                player_wire_jumpSpeed = 0.0f;
                wire_speed = wire_start_speed;
                wire_dash = false;
            }
        }
        // 左側の壁に当たった場合
        else if (((player.moveSpeed < 0.0f) ||
            (is_hooking && player_wire_moveSpeed < 0.0f)) &&
            playerLeftUp.y + playerLength.y > rectPos.y &&
            playerLeftUp.y < rectPos.y + rectSize.y)
        {
            // プレイヤーを壁の右側に移動させる
            player.pos.x = rectPos.x + rectSize.x
                + player.pivot.x * fabsf(player.scale.x);

            // 横方向の移動速度をリセット
            player.moveSpeed = 0.0f;

            // ワイヤー使用中ならワイヤーの移動速度もリセット
            if (is_hooking)
            {
                player_wire_moveSpeed = 0.0f;
                player_wire_jumpSpeed = 0.0f;
                wire_speed = wire_start_speed;
                wire_dash = false;
            }
        }
    }
}

// カーソルと四角形の当たり判定
void cursor_vs_rect(const OBJ2D& obj)
{
    VECTOR2 rectPos;
    VECTOR2 rectSize;
    VECTOR2 playerLeftUp;
    VECTOR2 playerLength;

    // 判定する四角形の左上座標とサイズを取得
    get_rect_info(obj, rectPos, rectSize);

    // 四角形の右端と下端の座標を計算
    float right = rectPos.x + rectSize.x;
    float bottom = rectPos.y + rectSize.y;

    // カーソルが四角形の範囲内に入っているか判定
    if (Collision2D::point_in_rect(
        cursor.pos,
        rectPos,
        rectSize))
    {
        // 右側から入った場合
        if (cursor.old_pos.x >= right)
        {
            // カーソルを四角形の右端に戻す
            cursor.pos.x = right;
        }
        // 左側から入った場合
        else if (cursor.old_pos.x <= rectPos.x)
        {
            // カーソルを四角形の左端に戻す
            cursor.pos.x = rectPos.x;
        }
        // 下側から入った場合
        else if (cursor.old_pos.y >= bottom)
        {
            // カーソルを四角形の下端に戻す
            cursor.pos.y = bottom;
        }
        // 上側から入った場合
        else if (cursor.old_pos.y <= rectPos.y)
        {
            // カーソルを四角形の上端に戻す
            cursor.pos.y = rectPos.y;
        }
    }
}

// ワイヤーと四角形の当たり判定
bool wire_vs_rect(const OBJ2D& obj, float x, float y)
{
    // 判定する四角形の座標とサイズを保存する変数
    VECTOR2 pos;
    VECTOR2 size;

    // 引数で受け取った四角形の情報を取得
    get_rect_info(obj, pos, size);

    // ワイヤーの座標が四角形の範囲内に入っているか判定
    // -20と+20はワイヤーの判定範囲に余裕を持たせるため
    if (x >= pos.x - 20 &&
        x <= pos.x + size.x + 20 &&
        y >= pos.y - 20 &&
        y <= pos.y + size.y + 20)
    {
        // 四角形に当たっている
        return true;
    }

    // 四角形に当たっていない
    return false;
}

// 2つの四角形が重なっているか判定
bool is_overlap(const OBJ2D& obj1, const OBJ2D& obj2)
{
    VECTOR2 pos1;
    VECTOR2 size1;

    VECTOR2 pos2;
    VECTOR2 size2;

    get_rect_info(obj1, pos1, size1);
    get_rect_info(obj2, pos2, size2);

    return Collision2D::rect_vs_rect(pos1, size1, pos2, size2);
}

// ブロックをランダムに配置する
void block_random_pos(OBJ2D& block, int square_count, int rectangle_count)
{
    VECTOR2 pos;
    VECTOR2 size;

    get_rect_info(block, pos, size);

    // 背景からはみ出さない最大座標
    int maxX = BACKGROUND_TEX_X - static_cast<int>(size.x);
    int maxY = BACKGROUND_TEX_Y - static_cast<int>(size.y);

    // 最大1000回まで配置を試す
    for (int i = 0; i < 1000; i++)
    {
        float x = static_cast<float>(rand() % (maxX + 1));
        float y = static_cast<float>(rand() % (maxY + 1));

        block.pos.x = x + block.pivot.x * fabsf(block.scale.x);
        block.pos.y = y + block.pivot.y * fabsf(block.scale.y);

        // 重なっていなければ配置完了
        if (block_check(block, square_count, rectangle_count))
        {
            return;
        }
    }

    printf("ブロックの配置に失敗しました\n");
}

// ブロックを配置できるか判定
bool block_check(const OBJ2D& block, int square_count, int rectangle_count)
{
    // プレイヤーとの重なり判定
    if (is_overlap(block, player))
    {
        return false;
    }

    // 敵との重なり判定
    for (int i = 0; i < ENEMY_MAX; i++)
    {
        if (enemy[i].hp <= 0)
            continue;

        if (is_overlap(block, enemy[i]))
        {
            return false;
        }
    }

    // 正方形との重なり判定
    for (int i = 0; i < square_count; i++)
    {
        if (is_overlap(block, square[i]))
        {
            return false;
        }
    }

    // 長方形との重なり判定
    for (int i = 0; i < rectangle_count; i++)
    {
        if (is_overlap(block, rectangle[i]))
        {
            return false;
        }
    }

    return true;
}