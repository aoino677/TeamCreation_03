#include "player.h"
#include "chase_enemy.h"
#include "OBJ2D.h"
#include "background.h"

OBJ2D player;

//画像
Sprite* sprPlayer;

//state
int player_state = 0;

//ジャンプ処理
float spin_angle = 0.0f;
float FULL_CIRCLE = -ToRadian(360.0f);
bool is_jumping = false;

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
	//地面にいるとき1回ジャンプ可能
	if ((TRG(0) & PAD_START) && !is_jumping)
	{
		player.jumpSpeed = JUMP_POWER;
		player.angle = 0.0f;
		spin_angle = 0.0f;
		is_jumping = true;
	}

	//重力と位置更新
	player.jumpSpeed += GRAVITY;
	player.pos.y += player.jumpSpeed;

	//1回転
	if (is_jumping)
	{
		const float step_angle = -ToRadian(8.0f); 
		if (spin_angle > FULL_CIRCLE)
		{
			spin_angle += step_angle;
			if (spin_angle < FULL_CIRCLE)
			{
				spin_angle = FULL_CIRCLE;
			}
		}
		player.angle = spin_angle;
	}

	//地面に着地したらリセット
	if (player.pos.y >= GROUND_Y)
	{
		player.pos.y = GROUND_Y;
		player.jumpSpeed = 0.0f;
		player.angle = 0.0f;
		spin_angle = 0.0f;
		is_jumping = false;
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

	//当たり判定描画(デバック)
	const float cx = player.pos.x;
	const float cy = player.pos.y;
	const float len = 16;
	const float thickness = 2.0f;
	primitive::rect(cx - len, cy - thickness * 0.5f, len * 2.0f, thickness);
	primitive::rect(cx - thickness * 0.5f, cy - len, thickness, len * 2.0f);

	
}