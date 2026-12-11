#include "enemy.h"
#include "player.h"
#include "background.h"

OBJ2D enemy;

//画像
Sprite* sprEnemySoldierL;                    //兵隊画像（歩み1）
Sprite* sprEnemySoldierR;

//state
int enemy_state;

int difficulty = 1;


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
		sprEnemySoldierL =sprite_load(L"Data/Images/soldierL.png");
		sprEnemySoldierR =sprite_load(L"Data/Images/soldierR.png");

		enemy_state++;
		break;

	case 1:
		//初期設定
		enemy.pos = {2000.0f, 650.0f };//位置
		enemy.scale = { 1.0f, 1.0f };  //スケール
		enemy.texPos = { 0,0 };        //画像位置
		enemy.texSize = { 128,128 };   //画像サイズ
		enemy.pivot = { 0,64 };        //基準点
		enemy.color = { 1,1,1,1 };     //色
		
		enemy_state++;
		break;
	
	
	case 2:
		
		break;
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




















void enemy_render()
{
	sprite_render(
		sprEnemySoldierL,
		enemy.pos.x, enemy.pos.y,
		enemy.scale.x, enemy.scale.y,
		0, 0,
		enemy.texSize.x, enemy.texSize.y,
		enemy.pivot.x, enemy.pivot.y,
        enemy.angle
	);
}