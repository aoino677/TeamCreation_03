#include "player.h"
#include "enemy.h"
#include "background.h"
#include "terrain.h"


OBJ2D player;

//画像
Sprite* sprPlayer;

//state
int player_state;

//ジャンプ・回転
float spin_angle;
bool is_jumping;

//スピード
float accel_rate;
float break_rate;
float speed_rate;
float speed_bar_max;

//パリィ・ブースト
int parry_timer;
float parry_boost;
int boost_timer;

//当たり判定
float enemy_Vec_x;
float enemy_Vec_y;
float enemy_Vec;

void player_init()
{
	player_state = 0;
	spin_angle = 0.0f;
	is_jumping = false;
	parry_timer = 0;
	parry_boost = 1.0f;
	boost_timer = 0;
	accel_rate = 0;
	break_rate = 0;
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
		player.pos = { 800.0f, 800.0f };
		player.scale = { 1.0f, 1.0f };
		player.texSize = { 256, 128 };
		player.pivot = { 128, 64 };
		player.color = { 1, 1, 1, 1 };
		
		player_state++;
		break;

	case 2:
		player_move();     //動き
		player_jump();     //ジャンプ
		player_parry();    //パリィ

		break;
	}
}

void player_move()
{
	if (player.moveSpeed > PLAYER_MAX_SPEED)
		player.moveSpeed = PLAYER_MAX_SPEED;
	if (player.moveSpeed < PLAYER_MIN_SPEED)
		player.moveSpeed = PLAYER_MIN_SPEED;
	
	//ブレーキ
	if (STATE(0) & PAD_RIGHT)
	{
		accel_rate += 0.2;
		if (accel_rate > 1)
			accel_rate = 1;
		
		player.moveSpeed -= PLAYER_ACCEL * accel_rate * 5;
		player.pos.x -= 5;
	}
	else
	{
		accel_rate += 0.2;
		if (accel_rate > 1)
			accel_rate = 1;

		player.moveSpeed += PLAYER_ACCEL ;
		player.pos.x += 2;
		background_x -= player.moveSpeed * accel_rate;
	}
	background_x -= player.moveSpeed;
	
	////ブーストタイマーを減らす
	//if (boost_timer > 0)
	//	boost_timer--;
	//
	////ブーストタイマーが0になるまでブースト
	//if (boost_timer > 0)
	//{
	//	//パリィ成功でスピードアップして前へ進む
	//	player.moveSpeed += PLAYER_ACCEL * parry_boost;
	//	if (player.moveSpeed > PLAYER_MAX_SPEED * parry_boost)
	//		player.moveSpeed = PLAYER_MAX_SPEED * parry_boost;

	//	player.pos.x += player.moveSpeed;
	//	background_x -= player.moveSpeed * 2;
	//}
	////通常時
	//else
	//{
	//	//少しずつ後ろへ下がる
	//	player.moveSpeed = PLAYER_MAX_SPEED;
	//	player.pos.x -= 2.0f;
	//	background_x -= player.moveSpeed;
	//}

	//制限範囲
	if (player.pos.x > PLAYER_MAX_X)
		player.pos.x = PLAYER_MAX_X;
	if (player.pos.x < PLAYER_MIN_X)
		player.pos.x = PLAYER_MIN_X;
}

void player_jump()
{
	//スペースキーでジャンプ
	if ((TRG(0) & PAD_TRG1) && !is_jumping)
	{
		player.jumpSpeed = JUMP_POWER;
		spin_angle = 0.0f;
		is_jumping = true;
	}

	player.jumpSpeed += GRAVITY;
	player.pos.y += player.jumpSpeed;

	//1回転
	if (is_jumping)
	{
		spin_angle -= ToRadian(8.0f);
		player.angle = spin_angle;
	}

	//着地
	float groundY = terrain_get_height(player.pos.x);

	if (player.pos.y >= groundY - 64)
	{
		player.pos.y = groundY - 64;
		player.jumpSpeed = 0.0f;
		player.angle = 0.0f;
		is_jumping = false;
	}
}

void player_parry()
{
	//パリィタイマー減少
	if (parry_timer > 0)
		parry_timer--;

	//パリィ入力(0.2秒）
	if (TRG(0) & PAD_START)
	{
		parry_timer = 6;
	}

	//敵との当たり判定
	enemy_Vec_x = enemy.pos.x - player.pos.x;
	enemy_Vec_y = enemy.pos.y - player.pos.y;
	enemy_Vec = sqrtf(enemy_Vec_x * enemy_Vec_x + enemy_Vec_y * enemy_Vec_y);

	//パリィタイマーが0になるまで有効
	if (parry_timer > 0)
	{
		if (enemy_Vec <= 20.0f )
		{
			parry_timer = 0;
			parry_boost += 2.5f;
			boost_timer = 45;
			enemy.pos.x = 2500.0f;
		}
		/*else if (enemy_Vec <= 50.0f)
		{
			parry_timer = 0;
			parry_boost = 3.0f;
			boost_timer = 45;
			enemy.pos.x = 2500.0f;
		}*/
	}
}

void player_speed_render()
{
	speed_rate = player.moveSpeed / PLAYER_MAX_SPEED;
	if (speed_rate < 0.0f) speed_rate = 0.0f;
	if (speed_rate > 1.0f) speed_rate = 1.0f;

	speed_bar_max = 440.0f * speed_rate;

	primitive::rect(
		1375, 25,
		speed_bar_max, 100,
		0, 0,
		0,
		0.0f, 1.0f, 0.1f);
}



void player_render()
{
	player_speed_render();
	
	
	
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