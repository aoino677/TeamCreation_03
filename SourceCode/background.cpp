#include "background.h"
#include "camera.h"

OBJ2D background;
Sprite* SPRbackground;

int background_state;
int background_timer;
float background_x = 0.0f;

void BackGround_init()
{
	background_state = 0;
	background_timer = 0;
	background_x = 0.0f;
}

void BackGround_update()
{
	switch (background_state)
	{
	case 0:
		SPRbackground = sprite_load(L"Data/Images/haikei_sin.png");

		background_state++;
		break;
	case 1:
		background = {};
		background.pos = { 1000, 0 };
		background.scale = { 1.0f, 1.0f };
		background.texSize = { BACKGROUND_TEX_X , BACKGROUND_TEX_Y };
		background.color = { 1, 1, 1, 1 };

		background_state++;
		break;
	}
}

void BackGround_render()
{
	GameLib::clear(0.4f, 0.3f, 1.0f);
	
	// 1–‡–Ú
	sprite_render(
		SPRbackground,
		background_x-camera.x- camera.shakeX, background.pos.y- camera.y- camera.shakeX,
		background.scale.x, background.scale.y,
		0, 0,
		background.texSize.x, background.texSize.y,
		0, 0,
		ToRadian(0),
		1, 1, 1, 1
	);
}

void BackGround_deinit()
{
	safe_delete(SPRbackground);
}
