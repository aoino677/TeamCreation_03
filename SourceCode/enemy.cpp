#include "enemy.h"
#include "player.h"
#include "camera.h"
#include "background.h"

OBJ2D enemy[ENEMY_MAX];

//画像
Sprite* sprEnemySoldierL;                    //兵隊画像（歩み1）
Sprite* sprEnemySoldierR;

//state
int enemy_state;

int difficulty = 1;

float posX_enemy[ENEMY_MAX];
float posY_enemy[ENEMY_MAX];
float LengthX_enemy[ENEMY_MAX];
float LengthY_enemy[ENEMY_MAX];


void enemy_init()
{
	enemy_state = 0;
}

void enemy_deinit()
{
	safe_delete(sprEnemySoldierL);
	safe_delete(sprEnemySoldierR);
}

void enemy_update()
{
	switch (enemy_state)
	{
	case 0:
		//画像読み込み
		sprEnemySoldierL = sprite_load(L"Data/Images/soldierL.png");
		sprEnemySoldierR = sprite_load(L"Data/Images/soldierR.png");

		enemy_state++;
		break;

	case 1:
		//初期設定
		for (int i = 0; i < ENEMY_MAX; i++)
		{
			enemy[i].pos = { 200.0f*i, 650.0f };//位置
			enemy[i].scale = { 0.5, 0.5 };  //スケール
			enemy[i].texPos = { 0,0 };        //画像位置
			enemy[i].texSize = { 80,192 };   //画像サイズ
			enemy[i].pivot = { 0,0 };        //基準点
			enemy[i].color = { 1,1,1,1 };     //色
		}
		

		enemy_state++;
		break;


	case 2:
		player_vs_enemy();
		enemy_move();
		break;
	}
}

void enemy_move()
{
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		enemy[i].pos.x++;
	}
	
}


//難易度ごとのHP・スピード・攻撃力
void get_enemy_status_by_difficulty(int type, int& hp, float& speed, int& attack)
{
	// EASY
	if (difficulty == 0)
	{
		if (type == ENEMY_TYPE_SOLDIER) { hp = 2;    speed = 3.8f; attack = 1; }

	}
	// NORMAL
	else if (difficulty == 1)
	{
		if (type == ENEMY_TYPE_SOLDIER) { hp = 1;    speed = 8.0f; attack = 1; }

	}
	// HARD
	else if (difficulty == 2)
	{
		if (type == ENEMY_TYPE_SOLDIER) { hp = 5;    speed = 8.0f; attack = 2; }
	}
}

void player_vs_enemy()
{
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		//squareの当たり判定の左上座標
		posX_enemy[i] = enemy[i].pos.x - (enemy[i].pivot.x * fabsf(enemy[i].scale.x));
		posY_enemy[i] = enemy[i].pos.y - (enemy[i].pivot.y * fabsf(enemy[i].scale.y));
		//squareの横幅と高さ
		LengthX_enemy[i] = enemy[i].texSize.x * fabsf(enemy[i].scale.x);
		LengthY_enemy[i] = enemy[i].texSize.y * fabsf(enemy[i].scale.y);
	}
	
	
}

void enemy_render()
{
	
	
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		float left = (posX_enemy[i] - 20.0f) - camera.x;
		float top = (posY_enemy[i] - 20.0f) - camera.y;
		float width = LengthX_enemy[i] + 40.0f; 
		float height = LengthY_enemy[i] + 40.0f;

		primitive::rect(left, top, width, height);
		
		sprite_render(
			sprEnemySoldierL,
			enemy[i].pos.x - camera.x, enemy[i].pos.y - camera.y,
			enemy[i].scale.x, enemy[i].scale.y,
			0, 0,
			enemy[i].texSize.x, enemy[i].texSize.y,
			enemy[i].pivot.x, enemy[i].pivot.y,
			enemy[i].angle);
	}
}