#include "mapchip.h"
#include "collision2D.h"
#include "player.h"
#include "camera.h"
#include "cursor.h"

OBJ2D square;
Sprite* sprsquare;

int square_state;
int square_timer;

// squareの当たり判定に使用する座標・サイズ
float posX_square;
float posY_square;
float LengthX_square;
float LengthY_square;

// プレイヤーの左上座標とサイズ
VECTOR2 playerLeftUp;
VECTOR2 playerLength;

void square_init()
{
	square_state = 0;
	square_timer = 0;
}

void square_update()
{
	switch (square_state)
	{
	case 0:
		sprsquare = sprite_load(L"Data/Images/square.png");

		square_state++;
		break;
	case 1:
		square = {};
		square.pos = { 700, -200 };
		square.scale		= { SQUARE_SCALE_X, SQUARE_SCALE_Y };
		square.texSize  = { SQUARE_TEX_X,    SQUARE_TEX_Y };
		square.pivot		= { SQUARE_PIVOT_X, SQUARE_PIVOT_Y };
		square.color		= { 1.0f, 1.0f, 1.0f, 1.0f };

		square_state++;
		break;
	case 2:
		player_vs_square();
		//cursor_vs_square();
		break;
	}
}

void square_render()
{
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
}

void square_deinit()
{
	safe_delete(sprsquare);
}

// プレイヤーと正方形の当たり判定
void player_vs_square()
{
	//squareの当たり判定の左上座標
	posX_square = square.pos.x - (square.pivot.x * fabsf(square.scale.x));
	posY_square = square.pos.y - (square.pivot.y * fabsf(square.scale.y));
	//squareの横幅と高さ
	LengthX_square = square.texSize.x * fabsf(square.scale.x);
	LengthY_square = square.texSize.y * fabsf(square.scale.y);
	//プレイヤーの左上座標
	playerLeftUp = player.pos - VECTOR2{
		player.pivot.x * fabsf(player.scale.x),
		player.pivot.y * fabsf(player.scale.y)
	};
	//プレイヤーの横幅と高さ
	playerLength = VECTOR2{
		player.texSize.x * fabsf(player.scale.x),
		player.texSize.y * fabsf(player.scale.y)
	};
	if (Collision2D::rect_vs_rect(
		{ posX_square, posY_square },
		{ LengthX_square , LengthY_square },
		playerLeftUp, playerLength))
	{
		//床に当たった場合
		if (((player.jumpSpeed > 0.0f) || (is_hooking && player_wire_jumpSpeed > 0.0f)) && player.pos.y < posY_square + playerLength.y / 2)
		{
			player.pos.y = posY_square - playerLength.y / 2;
			player.jumpSpeed = 0.0f;
			player.angle = 0.0f;
			is_jumping = false;

			if (is_hooking)
			{
				player_wire_jumpSpeed = 0.0f;
				wire_speed = wire_start_speed;
				wire_dash = false;
			}
		}
		//天井に当たった場合
		else if (((player.jumpSpeed < 0.0f) || (is_hooking && player_wire_jumpSpeed < 0.0f)) && player.pos.y > posY_square + LengthY_square - playerLength.y / 2)
		{
			player.pos.y = posY_square + LengthY_square + playerLength.y / 2;
			player.jumpSpeed = 0.0f;

			if (is_hooking)
			{
				player_wire_jumpSpeed = 0.0f;
				wire_speed = wire_start_speed;
				wire_dash = false;
			}
		}
		//右側の壁に当たった場合
		else if (((player.moveSpeed > 0.0f) || (is_hooking && player_wire_moveSpeed > 0.0f)) && player.pos.y > posY_square + playerLength.y / 2)
		{
			player.pos.x = posX_square - playerLength.x + player.pivot.x * fabsf(player.scale.x);

			player.moveSpeed = 0.0f;

			if (is_hooking)
			{
				player_wire_moveSpeed = 0.0f;
				player_wire_jumpSpeed = 0.0f;
				wire_speed = wire_start_speed;
				wire_dash = false;
			}
		}
		//左側の壁に当たった場合
		else if (((player.moveSpeed < 0.0f) || (is_hooking && player_wire_moveSpeed < 0.0f)) && player.pos.y > posY_square + playerLength.y / 2)
		{
			player.pos.x = posX_square + LengthX_square + player.pivot.x * fabsf(player.scale.x);

			player.moveSpeed = 0.0f;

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

//// カーソルと正方形の当たり判定
//void cursor_vs_square()
//{
//	// squareの左上座標
//	posX_square = square.pos.x - (square.pivot.x * fabsf(square.scale.x));
//	posY_square = square.pos.y - (square.pivot.y * fabsf(square.scale.y));
//
//	// squareの横幅と高さ
//	LengthX_square = square.texSize.x * fabsf(square.scale.x);
//	LengthY_square = square.texSize.y * fabsf(square.scale.y);
//
//	// ブロックの右端と下端
//	float right = posX_square + LengthX_square;
//	float bottom = posY_square + LengthY_square;
//
//	// カーソルがブロックの中に入ったか判定
//	if (Collision2D::point_in_rect(
//		cursor.pos,
//		{ posX_square, posY_square },
//		{ LengthX_square, LengthY_square }))
//	{
//		// 右から入った場合
//		if (cursor.old_pos.x >= right)
//		{
//			cursor.pos.x = right;
//		}
//		// 左から入った場合
//		else if (cursor.old_pos.x <= posX_square)
//		{
//			cursor.pos.x = posX_square;
//		}
//		// 下から入った場合
//		else if (cursor.old_pos.y >= bottom)
//		{
//			cursor.pos.y = bottom;
//		}
//		// 上から入った場合
//		else if (cursor.old_pos.y <= posY_square)
//		{
//			cursor.pos.y = posY_square;
//		}
//	}
//}
