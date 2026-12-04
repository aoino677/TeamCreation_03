#include "player.h"
#include "OBJ2D.h"
#include "background.h"

OBJ2D player;

//画像
Sprite* sprPlayer;

//state
int player_state = 0;

void player_init()
{
	player_state = 0;
}

void player_deinit()
{
	safe_delete(sprPlayer);
}

void player_update()
{
	switch (player_state)
	{
	case 0:
		//画像読み込み
		sprPlayer = sprite_load(L"Data/Images/player.png");
		
		player_state++;
		break;

	case 1:	
		//初期設定
		player.pos = { 0.0f, 800.0f };   //位置
		player.scale={ 1.0f, 1.0f };    //スケール
		player.texPos={ 0,0 };          //画像位置
		player.texSize={ 256,128 };     //画像サイズ
		player.pivot={ 128,64 };        //基準点
		player.color={ 1,1,1,1 };       //色
		
		
		player_state++;
		break;

	case 2:
		player_move();
		player_jump();
		
	
		break;
	}
}

void player_move()
{
	if (STATE(0) & PAD_TRG1)
	{
		//押している間は右方向へ加速
		player.moveSpeed += PLAYER_ACCEL;
		if (player.pos.x > PLAYER_MAX_SPEED)
			player.moveSpeed = PLAYER_MAX_SPEED;
	}
	else
	{
		//離すと減速し後ろに戻る
		player.moveSpeed *= PLAYER_BREAK_RATE;
		if (player.moveSpeed < PLAYER_STOP_EPSILON)
			player.moveSpeed = 0.0f;
	}

	player.pos.x += player.moveSpeed;
	background_x -= player.moveSpeed;
	
	
	//初期位置にいなかったら戻す
	if (!(player.pos.x == PLAYER_MIN_X))
	{
		player.pos.x -= 10;
		background_x -= 10;
	}
	
	//移動範囲の制限
	if (player.pos.x > PLAYER_MAX_X)
		player.pos.x = PLAYER_MAX_X;
	if (player.pos.x < PLAYER_MIN_X)
		player.pos.x = PLAYER_MIN_X;
}

void player_jump()
{
	if ((TRG(0) & PAD_START) && player.pos.y == GROUND_Y)
	{
		player.jumpSpeed = JUMP_POWER;
		player.angle = ToRadian(-30.0f); 
	}

	//重力
	player.jumpSpeed += GRAVITY;
	player.pos.y += player.jumpSpeed;

	//地面に着地したら止める
	if (player.pos.y >= GROUND_Y)
	{
		player.pos.y = GROUND_Y;
		player.jumpSpeed = 0.0f;
		player.angle = 0.0f;
	}
}

void player_render()
{
	sprite_render(
		sprPlayer,
		player.pos.x, player.pos.y,
		player.scale.x, player.scale.y,
		0, 0,
		player.texSize.x, player.texSize.y,
		player.pivot.x, player.pivot.y,
		player.angle
	);
}