#include "mapchip.h"
#include "collision2D.h"
#include "player.h"
#include "camera.h"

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
		square.pos = { 0, 440 };
		square.scale		= { SQUARE_SCALE_X, SQUARE_SCALE_Y };
		square.texSize  = { SQUARE_TEX_X,    SQUARE_TEX_Y };
		square.pivot		= { SQUARE_PIVOT_X, SQUARE_PIVOT_Y };
		square.color		= { 1.0f, 1.0f, 1.0f, 1.0f };

		square_state++;
		break;
	case 2:
		player_vs_square();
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

	/*primitive::rect(
		posX_square, posY_square,
		LengthX_square, LengthY_square
		);*/
}

void square_deinit()
{
	safe_delete(sprsquare);
}

// プレイヤーと正方形の当たり判定
void player_vs_square()
{
	// squareの当たり判定の左上座標を計算
	// 基準点と拡大率、回収範囲を考慮する
	posX_square = square.pos.x - (square.pivot.x * square.scale.x);
	posY_square = square.pos.y - (square.pivot.y * square.scale.y);
	// squareの当たり判定の横幅と高さを計算
	LengthX_square = (square.texSize.x * square.scale.x);
	LengthY_square = (square.texSize.y * square.scale.y);
	// プレイヤーの画像の左上座標を計算
	playerLeftUp = player.pos - VECTOR2{
		player.pivot.x * player.scale.x,
		player.pivot.y * player.scale.y
	};
	// プレイヤーの画像の横幅と高さを計算
	playerLength = VECTOR2{
		player.texSize.x * player.scale.x,
		player.texSize.y * player.scale.y
	};
	if (Collision2D::rect_vs_rect(
		{ posX_square, posY_square },
		{ LengthX_square , LengthY_square },
		playerLeftUp, playerLength))
	{
		player.pos = { 1000 , 800 };
	}
	
}
