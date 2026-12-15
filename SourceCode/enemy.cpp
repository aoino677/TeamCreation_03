#include "enemy.h"
#include "player.h"
#include "camera.h"
#include "background.h"

OBJ2D enemy;

//画像
Sprite* sprEnemySoldierL;                    //兵隊画像（歩み1）
Sprite* sprEnemySoldierR;

//state
int enemy_state;

int difficulty = 1;

float posX_enemy;
float posY_enemy;
float LengthX_enemy;
float LengthY_enemy;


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
		enemy.pos = { 500.0f, 650.0f };//位置
		enemy.scale = { 0.5, 0.5 };  //スケール
		enemy.texPos = { 0,0 };        //画像位置
		enemy.texSize = { 80,192 };   //画像サイズ
		enemy.pivot = { 0,0 };        //基準点
		enemy.color = { 1,1,1,1 };     //色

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
	enemy.pos.x++;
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
	//squareの当たり判定の左上座標
	posX_enemy = enemy.pos.x - (enemy.pivot.x * fabsf(enemy.scale.x));
	posY_enemy = enemy.pos.y - (enemy.pivot.y * fabsf(enemy.scale.y));
	//squareの横幅と高さ
	LengthX_enemy = enemy.texSize.x * fabsf(enemy.scale.x);
	LengthY_enemy = enemy.texSize.y * fabsf(enemy.scale.y);
}


void enemy_render()
{
	sprite_render(
		sprEnemySoldierL,
		enemy.pos.x - camera.x, enemy.pos.y - camera.y,
		enemy.scale.x, enemy.scale.y,
		0, 0,
		enemy.texSize.x, enemy.texSize.y,
		enemy.pivot.x, enemy.pivot.y,
		enemy.angle
	);
}