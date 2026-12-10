#include "player.h"
#include "enemy.h"
#include "background.h"
#include "cursor.h"

OBJ2D player;

VECTOR2 cursor_pos{};

//画像
Sprite* sprPlayer;

//state
int player_state;

//移動
float player_start_speed;
float player_accel;
float player_max_speed;
bool is_moving;

//フック
float hook_speed;
float player_Vec_x;
float player_Vec_y;
float hook_target_x = 0.0f;
float hook_target_y = 0.0f;
bool is_hooking;

//フック慣性用
float wire_vx = 0.0f;
float wire_vy = 0.0f;
bool is_wire_inertia = false;

//フック振り子
float wire_anchor_x = 0.0f;
float wire_anchor_y = 0.0f;
float rope_length = 0.0f;

//フックスピード
float wire_start_speed;
float wire_accel;
float wire_max_speed;

//ジャンプ・回転
int spin_dir = 0;             //回転方向
float full_circle;            //1回転(360度)
float spin_angle;             //左右の回転値
float angle_step;             //1フレームごとの回転値
float spun_angle;             //合計回転角度
bool is_jumping;              //ジャンプしているかどうか

//当たり判定
float enemy_Vec_x;
float enemy_Vec_y;
float enemy_Vec;

void player_init()
{
	player_state = 0;
	spin_angle = 0.0f;
	is_moving = false;
	is_jumping = false;
	is_hooking = false;
	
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
		sprPlayer = sprite_load(L"Data/Images/enemy.png");
		
		player_state++;
		break;

	case 1:
		//初期設定
		player.pos = { 800.0f, 800.0f };
		player.scale = { 0.5f, 0.5f };
		player.texSize = { 128, 128 };
		player.pivot = { 64, 64 };
		player.color = { 1, 1, 1, 1 };
		
		player_state++;
		break;

	case 2:
		cursor_pos.x = static_cast<float>(getCursorPosX());
		cursor_pos.y = static_cast<float>(getCursorPosY());
		
		player_move();     //移動
		player_jump();     //ジャンプ
		player_wire();     //ワイヤー

		break;
	}
}

void player_move()
{
	player_start_speed = PLYER_START_SPEED;
	player_accel       = PLYER_ACCEL;
	player_max_speed   = PLYER_MAX_SPEED;

	if (STATE(0) & PAD_RIGHT)
	{
		is_moving = true;
		is_wire_inertia = false;

		if (player.moveSpeed <= 0.0f)
			player.moveSpeed = player_start_speed;
		else
			player.moveSpeed += player_accel;

		if (player.moveSpeed > player_max_speed)
			player.moveSpeed = player_max_speed;
	}
	else if (STATE(0) & PAD_LEFT)
	{
		is_moving = true;
		is_wire_inertia = false;

		if (player.moveSpeed >= 0.0f)
			player.moveSpeed = -player_start_speed;
		else
			player.moveSpeed -= player_accel;

		if (player.moveSpeed < -player_max_speed)
			player.moveSpeed = -player_max_speed;
	}
	else
	{
		//ワイヤーを離した直後の慣性
		if (is_wire_inertia)
		{
			player.moveSpeed *= 0.95f;
			if (fabsf(player.moveSpeed) < 0.1f)
			{
				player.moveSpeed = 0.0f;
				is_wire_inertia = false;
			}
		}
		else
		{
			player.moveSpeed = 0.0f;
		}
	}

	if (player.moveSpeed != 0.0f)
	{
		player.pos.x += player.moveSpeed;
	}
}

void player_wire()
{
	const float reel_speed = 10.0f;  //1フレームごとにロープが短くなる量
	const float min_rope = 20.0f; //巻き取りの最小長さ
	const float swing_push = 0.5f;  //揺れながら左右に漕ぐ力

	if (STATE(0) & PAD_START)
	{
		is_wire_inertia = false;

		if (!is_hooking)
		{
			wire_anchor_x = cursor_pos.x;
			wire_anchor_y = cursor_pos.y;

			float dx = player.pos.x - wire_anchor_x;
			float dy = player.pos.y - wire_anchor_y;
			rope_length = sqrtf(dx * dx + dy * dy);

			if (rope_length < min_rope)
			{
				rope_length = min_rope;
			}

			wire_vx = player.moveSpeed;
			wire_vy = player.jumpSpeed;

			is_hooking = true;
			is_jumping = false;
			player.moveSpeed = 0.0f;
			player.jumpSpeed = 0.0f;
			player.angle = 0.0f;
		}

		//ロープを少しずつ短くする（巻き取り）
		rope_length -= reel_speed;
		if (rope_length < min_rope)
		{
			rope_length = min_rope;
		}

		//重力で下へ引く
		wire_vy += GRAVITY;

		//左右キーで揺れに勢いをつける
		if (STATE(0) & PAD_RIGHT)
		{
			wire_vx += swing_push;
		}
		else if (STATE(0) & PAD_LEFT)
		{
			wire_vx -= swing_push;
		}

		//仮移動
		float next_x = player.pos.x + wire_vx;
		float next_y = player.pos.y + wire_vy;

		//支点から仮位置までの距離と方向
		float rx = next_x - wire_anchor_x;
		float ry = next_y - wire_anchor_y;
		float dist = sqrtf(rx * rx + ry * ry);

		if (dist > 0.0001f)
		{
			float nx = rx / dist;
			float ny = ry / dist;

			//現在のロープ長（rope_length）を超えたら円弧上に引き戻す
			if (dist > rope_length)
			{
				next_x = wire_anchor_x + nx * rope_length;
				next_y = wire_anchor_y + ny * rope_length;

				//巻き取りで縮んだ分だけ支点方向へ少し引き寄せる
				float pull = (dist - rope_length) * 0.5f;
				next_x -= nx * pull;
				next_y -= ny * pull;

				float outward_speed = wire_vx * nx + wire_vy * ny;
				if (outward_speed > 0.0f)
				{
					wire_vx -= outward_speed * nx;
					wire_vy -= outward_speed * ny;
				}
			}
		}

		wire_vx *= 0.992f;
		wire_vy *= 0.992f;

		player.pos.x = next_x;
		player.pos.y = next_y;

		if (TRG(0) & PAD_TRG4)
		{
			player.pos.x = wire_anchor_x;
			player.pos.y = wire_anchor_y;
		}
	}
	else
	{
		//途中で離した瞬間の勢いで飛び出す
		if (is_hooking)
		{
			is_hooking = false;

			const float release_boost = 1.3f;
			player.moveSpeed = wire_vx * release_boost;
			player.jumpSpeed = wire_vy * release_boost;
			is_wire_inertia = true;

			wire_vx = 0.0f;
			wire_vy = 0.0f;
		}
	}
}

void player_jump()
{
	//フック中はジャンプ・重力処理を止める
	if (is_hooking)
		return;
	
	//スペースキーでジャンプ
	if ((TRG(0) & PAD_UP) && !is_jumping)
	{
		player.jumpSpeed = JUMP_POWER;
		spin_angle = 0.0f;
		spun_angle = 0.0f;
		is_jumping = true;

		//ジャンプした瞬間の方向を記憶(１:右方向/２:左方向)
		if (STATE(0) & PAD_RIGHT)
		    spin_dir = 1;
		else if (STATE(0) & PAD_LEFT)
		    spin_dir = -1;
		else
			spin_dir = 1; //何も押していない場合は右回転
	}

	player.jumpSpeed += GRAVITY;
	player.pos.y += player.jumpSpeed;

	//1回転
	if (is_jumping && spin_dir != 0)
	{
		full_circle = ToRadian(360.0f);
		angle_step = ToRadian(12.0f);

		if (spun_angle < full_circle)
		{
			//残り角度よりステップが大きい場合はぴったり360度で止める
			if (spun_angle + angle_step > full_circle)
				angle_step = full_circle - spun_angle;
			
			spun_angle += angle_step;
			spin_angle += angle_step * spin_dir;
			player.angle = spin_angle;
		}
	}

	//着地
	if (player.pos.y >= GROUND_Y)
	{
		player.pos.y = GROUND_Y;
		player.jumpSpeed = 0.0f;
		player.angle = 0.0f;
		spin_angle = 0.0f;
		spun_angle = 0.0f;
		spin_dir = 0;
		is_jumping = false;
	}
}

void player_render()
{
	if(is_hooking)
	    primitive::line(player.pos, cursor_pos);
	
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