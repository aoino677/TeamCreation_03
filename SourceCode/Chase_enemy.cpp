#include "Chase_enemy.h"
#include "player.h"
#include "OBJ2D.h"


OBJ2D chase_enemy;

//画像
Sprite* sprChaseEnemy;

//state
int chase_enemy_state = 0;

//当たり判定
float player_left = player.pos.x - PLAYER_HIT_HALF_W;
float player_right = player.pos.x + PLAYER_HIT_HALF_W;
float beam_left = chase_enemy.pos.x;
float beam_right = chase_enemy.pos.x + BEAM_WIDTH;

void chase_enemy_init()
{
	chase_enemy_state = 0;
}

void chase_enemy_deinit()
{
	safe_delete(sprChaseEnemy);
}

void chase_enemy_update()
{
	switch (chase_enemy_state)
	{
	case 0:
		//画像読み込み
		sprChaseEnemy= sprite_load(L"Data/Images/chase_enemy.png");

		chase_enemy_state++;
		break;

	case 1:
		//初期設定
		chase_enemy.pos = { ENEMY_START_X, 540.0f };
		chase_enemy.scale = { 1.0f, 1.0f };
		chase_enemy.texSize = { 30, 1080 };
		chase_enemy.pivot = { 15, 540 };
		chase_enemy.color = { 1, 1, 1, 1 };

		chase_enemy_state++;
		break;

	case 2:
		chase_enemy_move();
		
		if (chase_enemy_hit())
			nextScene = SCENE_RESULT;
		
		break;
	}
}

void chase_enemy_move()
{
	//プレイヤーが遅いほど前に出て、速いほど後ろへ下がる
	chase_enemy.moveSpeed = (CHASE_ENEMY_SPEED - player.moveSpeed) * 0.25f;
	chase_enemy.pos.x += chase_enemy.moveSpeed;

	//移動制限
	if (chase_enemy.pos.x < CHASE_ENEMY_MIN_X)
		chase_enemy.pos.x = CHASE_ENEMY_MIN_X;
	if (chase_enemy.pos.x > CHASE_ENEMY_MAX_X)
		chase_enemy.pos.x = CHASE_ENEMY_MAX_X;
}

bool chase_enemy_hit()
{
	//完全に画面左外へ退避している間は当たらない
	if (chase_enemy.pos.x + BEAM_WIDTH < 0.0f)
		return false;
	
	//当たり判定
	player_left = player.pos.x - PLAYER_HIT_HALF_W;
	player_right = player.pos.x + PLAYER_HIT_HALF_W;
	beam_left = chase_enemy.pos.x;
	beam_right = chase_enemy.pos.x + BEAM_WIDTH;

	return (player_right >= beam_left) && (player_left <= beam_right);
}

void chase_enemy_render()
{
	sprite_render(
		sprChaseEnemy,
		chase_enemy.pos.x, chase_enemy.pos.y,
		chase_enemy.scale.x, chase_enemy.scale.y,
		0, 0,
		chase_enemy.texSize.x, chase_enemy.texSize.y,
		chase_enemy.pivot.x, chase_enemy.pivot.y
	);
	
}