#include "mapchip.h"
#include "collision2D.h"
#include "player.h"
#include "camera.h"
#include "cursor.h"

OBJ2D square;
Sprite* sprsquare;

OBJ2D rectangle;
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
		square = {};
		square.pos		= { 800, -200 };
		square.scale		= { SQUARE_SCALE_X, SQUARE_SCALE_Y };
		square.texSize  = { SQUARE_TEX_X,    SQUARE_TEX_Y };
		square.pivot		= { SQUARE_PIVOT_X, SQUARE_PIVOT_Y };
		square.color		= { 1.0f, 1.0f, 1.0f, 1.0f };

		// 長方形の初期設定
		rectangle = {};
		rectangle.pos		= { 0, 900 };
		rectangle.scale		= { RECTANGLE_SCALE_X, RECTANGLE_SCALE_Y };
		rectangle.texSize	= { RECTANGLE_TEX_X,    RECTANGLE_TEX_Y };
		rectangle.pivot		= { RECTANGLE_PIVOT_X, RECTANGLE_PIVOT_Y };
		rectangle.color		= { 1.0f, 1.0f, 1.0f, 1.0f };

		square_state++;
		break;
	case 2:
		player_vs_rect(square);
		player_vs_rect(rectangle);

		cursor_vs_rect(rectangle);
		cursor_vs_rect(square);
		break;
	}
}

void rect_render()
{
	//正方形の描画
	sprite_render(
		sprsquare,
		square.pos.x - camera.x, square.pos.y - camera.y,
		square.scale.x, square.scale.y,
		0, 0,
		square.texSize.x, square.texSize.y,
		square.pivot.x, square.pivot.y,
		ToRadian(0),
		square.color.x, square.color.y, square.color.z, square.color.w
	);

	// 長方形の描画
	sprite_render(
		sprrectangle,
		rectangle.pos.x - camera.x, rectangle.pos.y - camera.y,
		rectangle.scale.x, rectangle.scale.y,
		0, 0,
		rectangle.texSize.x, rectangle.texSize.y,
		rectangle.pivot.x, rectangle.pivot.y,
		ToRadian(0),
		rectangle.color.x, rectangle.color.y, rectangle.color.z, rectangle.color.w
	);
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
            player.pos.y > rectPos.y + playerLength.y / 2)
        {
            // プレイヤーを壁の左側に移動させる
            player.pos.x = rectPos.x - playerLength.x + player.pivot.x * fabsf(player.scale.x);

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
            player.pos.y > rectPos.y + playerLength.y / 2)
        {
            // プレイヤーを壁の右側に移動させる
            player.pos.x = rectPos.x + rectSize.x + player.pivot.x * fabsf(player.scale.x);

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