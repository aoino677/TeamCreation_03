#include "Chase_enemy.h"
#include "player.h"
#include "OBJ2D.h"
#include <cmath>

OBJ2D chase_enemy;

//画像
Sprite* sprEnemy;

//state
int chase_enemy_state = 0;


float rel_speed;
float move_delta;



void chase_enemy_init()
{
	chase_enemy_state = 0;
}

void chase_enemy_deinit()
{

}

void chase_enemy_update()
{
	switch (chase_enemy_state)
	{
	case 0:
		//画像読み込み
		
		chase_enemy_state++;
		break;

	case 1:
		//初期設定
		chase_enemy.pos = { ENEMY_START_X, 0.0f };

		chase_enemy_state++;
		break;

	case 2:
		chase_enemy_move();
		if (is_hit_chase_enemy())
		{
			nextScene = SCENE_RESULT;
		}
		break;
	}
}

void chase_enemy_move()
{
	chase_enemy.pos.y = 0.0f;

	//プレイヤーの速度が遅いほど前に出て、速いほど後ろへ下がる
	rel_speed = ENEMY_CHASE_SPEED - player.moveSpeed;

	//敵が後ろにいるときは少し強めに追い上げる
	move_delta = rel_speed;
	if (rel_speed > 0.0f && chase_enemy.pos.x < 100.0f)
	{
		move_delta = ENEMY_SURGE_SPEED - player.moveSpeed;
	}

	chase_enemy.pos.x += move_delta;

	//移動範囲の制限
	if (chase_enemy.pos.x < ENEMY_MIN_X)
		chase_enemy.pos.x = ENEMY_MIN_X;
	if (chase_enemy.pos.x > ENEMY_MAX_X)
		chase_enemy.pos.x = ENEMY_MAX_X;

}

bool is_hit_chase_enemy()
{
	// 完全に画面左外へ退避している間は当たらない
	if (chase_enemy.pos.x + BEAM_WIDTH < 0.0f)
	{
		return false;
	}

	float player_left = player.pos.x - PLAYER_HIT_HALF_W;
	float player_right = player.pos.x + PLAYER_HIT_HALF_W;
	float beam_left = chase_enemy.pos.x;
	float beam_right = chase_enemy.pos.x + BEAM_WIDTH;

	return (player_right >= beam_left) && (player_left <= beam_right);
}

void chase_enemy_render()
{
	primitive::rect(
		chase_enemy.pos.x, chase_enemy.pos.y,
		BEAM_WIDTH, BEAM_HEIGHT);
	
}