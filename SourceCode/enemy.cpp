#include "enemy.h"
#include "player.h"
#include "background.h"

OBJ2D enemy;

//画像
Sprite* sprEnemy;

//state
int enemy_state;


void enemy_init()
{
	enemy_state = 0;
}

void enemy_deinit()
{
	safe_delete(sprEnemy);
}

void enemy_update()
{
	switch (enemy_state)
	{
	case 0:
		//画像読み込み
		sprEnemy=sprite_load(L"Data/Images/enemy.png");

		enemy_state++;
		break;

	case 1:
		//初期設定
		enemy.pos = {2000.0f, 650.0f }; //位置
		enemy.scale = { 1.0f, 1.0f };   //スケール
		enemy.texPos = { 0,0 };         //画像位置
		enemy.texSize = { 128,128 };    //画像サイズ
		enemy.pivot = { 64,64 };        //基準点
		enemy.color = { 1,1,1,1 };      //色
		
		enemy_state++;
		break;
	
	
	case 2:
		enemy_move();
		
		break;
	}
}

void enemy_move()
{
	enemy.moveSpeed = player.moveSpeed * 2;
	enemy.pos.x -= enemy.moveSpeed;
	enemy.pos.x -= 10;
	if (enemy.pos.x < 0)
		enemy.pos.x = 2500;
}

void enemy_render()
{
	sprite_render(
		sprEnemy,
		enemy.pos.x, enemy.pos.y,
		enemy.scale.x, enemy.scale.y,
		0, 0,
		enemy.texSize.x, enemy.texSize.y,
		enemy.pivot.x, enemy.pivot.y,
        enemy.angle
	);
}