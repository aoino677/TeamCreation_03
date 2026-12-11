#include "player.h"
#include "camera.h"
#include "cursor.h"
#include "effect_player_afterimage.h"

OBJ2D player;

VECTOR2 cursor_pos{};

//画像
Sprite* sprPlayer;                //プレイヤー画像

//state
int player_state;                

//移動
float player_start_speed;            //プレイヤー初期スピード          
float player_accel;                  //プレイヤー加速度
float player_max_speed;              //プレイヤー最大スピード
bool is_moving;                      //移動しているかどうか

//ワイヤー
float player_Vec_x;              //
float player_Vec_y;
float hook_target_x = 0.0f;
float hook_target_y = 0.0f;
bool is_hooking;                     //ワイヤーを使っているかどうか

//ワイヤー慣性用
float player_wire_moveSpeed = 0.0f;
float player_wire_jumpSpeed = 0.0f;
float release_boost;
bool is_wire_inertia = false;

//ワイヤー
float wire_anchor_x = 0.0f;           //アンカーX座標位置
float wire_anchor_y = 0.0f;	          //アンカーY座標位置


//ワイヤースピード
float wire_speed;                    //ワイヤースピード
float wire_start_speed;              //ワイヤーの最小スピード
float wire_accel;                    //ワイヤー加速度
float wire_max_speed;                //ワイヤー最大スピード

//ワイヤーリール
float reel_speed = 10.0f;            //1フレームごとにロープが短くなる量
float min_rope = 20.0f;              //巻き取りの最小長さ
float swing_push = 0.2f;             //キーを押したときの左右に漕ぐ力

//ジャンプ・回転
int spin_dir = 0;                    //回転方向
float full_circle;                   //1回転(360度)
float spin_angle;                    //左右の回転値
float angle_step;                    //1フレームごとの回転値
float spun_angle;                    //合計回転角度
bool is_jumping;                     //ジャンプしているかどうか

float wire_length = 0.0f;            //ワイヤーの長さ
float wire_length_x;                 //ワイヤーのX座標の長さ
float wire_length_y;                 //ワイヤーのY座標の長さ

float wire_pull;                     //ワイヤーの引く強さ

float wire_next_x;                   //確認用仮X座標
float wire_next_y;                   //確認用仮Y座標


float wire_dist;                     //支点から仮座標の距離
float wire_dx;                       //支点から仮座標のX座標の長さ
float wire_dy;                       //支点から仮座標のY座標の長さ
float wire_dir_x;                    //支点からのX座標向き
float wire_dir_y;                    //支点からのY座標向き
float wire_out_speed;                //支点から離れる向きの速さ

bool wire_dash = false;


void player_init()
{
	afterimage_init();
	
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
		sprPlayer = sprite_load(L"Data/Images/player.png");
		
		player_state++;
		break;

	case 1:
		//初期設定
		player.pos = { 800.0f, 1000.0f };
		player.scale = { PLAYER_SCALE, PLAYER_SCALE };
		player.texSize = { PLAYER_TEX_W, PLAYER_TEX_H };
		player.pivot = { 64, 64 };
		player.color = { 0, 0, 0, 1 };
		player.act = PLAYER_IDLE;
		
		player_state++;
		break;

	case 2:
		//カーソルの位置
		cursor_pos.x = static_cast<float>(getCursorPosX());
		cursor_pos.y = static_cast<float>(getCursorPosY());
		
		player_move();     //移動
		player_jump();     //ジャンプ
		player_wire();     //ワイヤー
		player_act();      //アニメーション

		camera_update(player.pos.x, player.pos.y);   //カメラ

		break;
	}
}

void player_move()
{
	player_start_speed  = PLYER_START_SPEED;
	player_accel        = PLYER_ACCEL;
	player_max_speed    = PLYER_MAX_SPEED;

	//Dキーを押したとき
	if (STATE(0) & PAD_RIGHT)
	{
		is_moving = true;
		is_wire_inertia = false;

		//アニメーションをRUNに変更
		if (!is_jumping && !is_hooking)
		{
			if (player.act != PLAYER_RUN && player.act != PLAYER_RUN_MAIN)
				player.act = PLAYER_RUN;
		}
		
		//加速度を足し徐々に加速
		if (player.moveSpeed <= 0.0f)
			player.moveSpeed = player_start_speed;
		else
			player.moveSpeed += player_accel;

		//最大スピード
		if (player.moveSpeed > player_max_speed)
			player.moveSpeed = player_max_speed;
	}
	//Aキーを押したとき
	else if (STATE(0) & PAD_LEFT)
	{
		is_moving = true;
		is_wire_inertia = false;

		//アニメーションをRUNに変更
		if (!is_jumping && !is_hooking)
		{
			if (player.act != PLAYER_RUN && player.act != PLAYER_RUN_MAIN)
				player.act = PLAYER_RUN;
		}
		
		//加速度を足し徐々に加速
		if (player.moveSpeed >= 0.0f)
			player.moveSpeed = -player_start_speed;
		else
			player.moveSpeed -= player_accel;

		//最大スピード
		if (player.moveSpeed < -player_max_speed)
			player.moveSpeed = -player_max_speed;
	}
	//移動していない時
	else
	{
		is_moving = false;

		//アニメーションをIDLEに変更
		if (!is_jumping && !is_hooking)
		{
			if (player.act != PLAYER_IDLE && player.act != PLAYER_IDLE_MAIN)
				player.act = PLAYER_IDLE;
		}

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
	//右クリックを押したとき
	if (STATE(0) & PAD_START)
	{
		is_wire_inertia = false;

		wire_start_speed  = WIRE_START_SPEED;
		wire_accel        = WIRE_ACCEL;
		wire_max_speed    = WIRE_MAX_SPEED;
		
		//ワイヤーアニメーションに変更
		if (player.act != PLAYER_WIRE && player.act != PLAYER_WIRE_MAIN)
			player.act = PLAYER_WIRE;
		
		if (!is_hooking)
		{
			//ワイヤー初期化
			is_hooking = true;
			is_jumping = false;
			//player.moveSpeed = 0.0f;
			//player.jumpSpeed = 0.0f;
			player.angle = 0.0f;
			
			//カーソルの位置をアンカーに保存
			wire_anchor_x = cursor_pos.x;
			wire_anchor_y = cursor_pos.y;

			//向いている方向
			if (player.pos.x < wire_anchor_x)
				player.scale.x = 1.0f;
			else if (player.pos.x > wire_anchor_x)
				player.scale.x = -1.0f;
			
			//ワイヤーの長さを計算
			wire_length_x= player.pos.x - wire_anchor_x;
			wire_length_y = player.pos.y - wire_anchor_y;
			wire_length = sqrtf(wire_length_x * wire_length_x + wire_length_y * wire_length_y);

			//最小のワイヤーの長さ
			if (wire_length < min_rope)
				wire_length = min_rope;
			
			//現在のスピード・ジャンプ力を保存
			player_wire_moveSpeed = player.moveSpeed;
			player_wire_jumpSpeed = player.jumpSpeed;
		}

		//ロープの巻き取り
		if (wire_speed <= 0.0f)
			wire_speed = wire_start_speed;
		else
			wire_speed += wire_accel;
		wire_length -= wire_speed;
		if (wire_length < 0)
			wire_length = 0;
		
		//重力で下へ引く
		player_wire_jumpSpeed += GRAVITY;

		//左右キーで揺れに勢いをつける
		if (STATE(0) & PAD_RIGHT)
			player_wire_moveSpeed += swing_push;
		else if (STATE(0) & PAD_LEFT)
		    player_wire_moveSpeed -= swing_push;
		
		//次の仮の位置を保存(確認のため)
		wire_next_x = player.pos.x + player_wire_moveSpeed;
		wire_next_y = player.pos.y + player_wire_jumpSpeed;

		//支点からの横・縦の差と距離
		wire_dx = wire_next_x - wire_anchor_x;
		wire_dy = wire_next_y - wire_anchor_y;
		wire_dist = sqrtf(wire_dx * wire_dx + wire_dy * wire_dy);

		if (wire_dist > 0.0001f)
		{
			//正規化(長さを1にする）
			wire_dir_x = wire_dx / wire_dist;
			wire_dir_y = wire_dy / wire_dist;

			//ロープの長さを超えたら円の上に戻す
			if (wire_dist > wire_length)
			{
				//円周の計算(中心+向き＊半径)
				wire_next_x = wire_anchor_x + wire_dir_x * wire_length;
				wire_next_y = wire_anchor_y + wire_dir_y * wire_length;

				//縮んだ分だけ少し支点側へ引く
				wire_pull = (wire_dist - wire_length) * 0.5f;
				wire_next_x = wire_next_x - wire_dir_x * wire_pull;
				wire_next_y = wire_next_y - wire_dir_y * wire_pull;

				//離れる向きの速さだけを引く
				wire_out_speed = player_wire_moveSpeed * wire_dir_x + player_wire_jumpSpeed * wire_dir_y;
				if (wire_out_speed > 0.0f)
				{
					player_wire_moveSpeed = player_wire_moveSpeed - wire_out_speed * wire_dir_x;
					player_wire_jumpSpeed = player_wire_jumpSpeed - wire_out_speed * wire_dir_y;
				}
			}
		}

		//勢いを落とす
		player_wire_moveSpeed *= 0.992f;
		player_wire_jumpSpeed *= 0.992f;

		//円周上での移動を位置座標に代入
		player.pos.x = wire_next_x;
		player.pos.y = wire_next_y;

		//ワイヤーのダッシュ(仮)
		if (TRG(0) & PAD_TRG4)
		{
			wire_speed = 120;
			wire_dash = true;
		}
		if (wire_dash)
		{
			afterimage_update();
			afterimage_add(player.pos.x, player.pos.y);
		}
		if (wire_length == 0)
		{
			wire_dash = false;
			for (int i = 0; i < MAX_AFTERMAGE; i++)
			{
				afterimage_clear[i] = 0;
			}
		}
    }
	else
	{
		//途中で離した瞬間の勢いで飛び出す
		if (is_hooking)
		{
			is_hooking = false;
			//wire_dash = false;

			//ワイヤーを離した後の慣性
			release_boost = 2.0f;
			wire_speed *= 0.01f;
			player.moveSpeed = player_wire_moveSpeed * release_boost* wire_speed;
			player.jumpSpeed = player_wire_jumpSpeed * release_boost* wire_speed;
			is_wire_inertia = true;

			

			wire_speed = wire_start_speed;
			
			wire_dash = false;
			for (int i = 0; i < MAX_AFTERMAGE; i++)
			{
				afterimage_clear[i] = 0;
			}
		}
	}
}

void player_jump()
{
	//フック中はジャンプ・重力処理を止める
	if (is_hooking)
		return;
	
	//Wキーでジャンプ
	if ((TRG(0) & PAD_UP) && !is_jumping)
	{
		//ジャンプステータス初期化
		player.jumpSpeed = JUMP_POWER;
		spin_angle = 0.0f;
		spun_angle = 0.0f;
		is_jumping = true;

		//ジャンプアニメーションに変更
		if (player.act != PLAYER_JUMP && player.act != PLAYER_JUMP_MAIN)
			player.act = PLAYER_JUMP;

		//ジャンプした瞬間の方向を記憶(１:右方向/２:左方向)
		if (STATE(0) & PAD_RIGHT)
		    spin_dir = 1;
		else if (STATE(0) & PAD_LEFT)
		    spin_dir = -1;
		else
			spin_dir = 1; //何も押していない場合は右回転
	}

	//ジャンプ力と重力
	player.jumpSpeed += GRAVITY;
	player.pos.y += player.jumpSpeed;

	//1回転
	if (is_jumping )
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

		//着地時の次のアニメーション
		if (player.moveSpeed != 0.0f)
		{
			if (player.act != PLAYER_RUN && player.act != PLAYER_RUN_MAIN)
				player.act = PLAYER_RUN;
		}
		else
		{
			if (player.act != PLAYER_IDLE && player.act != PLAYER_IDLE_MAIN)
				player.act = PLAYER_IDLE;
		}
	}
}

void player_act()
{
	//向いている方向
	if (STATE(0) & PAD_RIGHT)
		player.scale.x = 1.0f;
	if (STATE(0) & PAD_LEFT)
		player.scale.x = -1.0f;

	switch (player.act)
	{
	case PLAYER_IDLE:
		//IDLE初期化
		player.anime = 0;
		player.anime_timer = 0;
		player.texPos = { player.texSize.x * 0, player.texSize.y * 0 };
		
		++player.act; 
		break;

	case PLAYER_IDLE_MAIN:
		//待機アニメーション
		player.texPos = { player.texSize.x * 0, player.texSize.y * 0 };
		
		break;

	case PLAYER_RUN:
		//RUN初期化
		player.anime = 0;
		player.anime_timer = 0;
		player.texPos = { player.texSize.x * 0, player.texSize.y * 2 };
		
		++player.act; 
		break;

	case PLAYER_RUN_MAIN:
		//RUNアニメーション
		if (player.anime_timer % 4 == 0)
		    player.anime = (player.anime + 1) % 8;
		
		player.texPos.x = player.anime * player.texSize.x;
		player.texPos.y = player.texSize.y * 2;

		++player.anime_timer;
		
		break;

	case PLAYER_JUMP:
		//JUMP初期化
		player.anime = 0;
		player.anime_timer = 0;
		player.texPos = { player.texSize.x * 0, player.texSize.y * 3 };

		++player.act; 
		break;

	case PLAYER_JUMP_MAIN:
		//JUMPアニメーション
		++player.anime_timer;
		if (player.anime_timer % 4 == 0)
		{
			if (player.anime < 3)
			    ++player.anime;
		}

		player.texPos.x = player.anime * player.texSize.x;
		player.texPos.y = player.texSize.y * 3;
		break;
	
	case PLAYER_WIRE:
		//WIRE初期化
		player.anime = 0;
		player.anime_timer = 0;
		player.texPos = { player.texSize.x * 0, player.texSize.y * 6 };

		++player.act;
		break;

	case PLAYER_WIRE_MAIN:
		//ワイヤーアニメーション
		++player.anime_timer;
		if (player.anime_timer % 3 == 0)
		{
			if (player.anime < 2)
			{
				++player.anime;
			}
		}

		player.texPos.x = player.anime * player.texSize.x;
		player.texPos.y = player.texSize.y * 6;
		break;
	}
}

void player_render()
{
    //仮ワイヤー
	if (is_hooking)
	{
		if (player.pos.x < wire_anchor_x)
			primitive::line(player.pos.x+20-camera.x, player.pos.y-30 - camera.y,cursor_pos.x - camera.x, cursor_pos.y - camera.y);
		else if (player.pos.x > wire_anchor_x)
			primitive::line(player.pos.x-20 - camera.x, player.pos.y-30 - camera.y,cursor_pos.x - camera.x, cursor_pos.y - camera.y);
	}
		
	
	sprite_render(
		sprPlayer,
		player.pos.x-camera.x, player.pos.y-camera.y,
		player.scale.x, player.scale.y,
		player.texPos.x,player.texPos.y,
		player.texSize.x, player.texSize.y,
		player.pivot.x, player.pivot.y,
		player.angle, 
		0, 0, 0, 1
	);
	afterimage_render(sprPlayer);
	
	debug::setString("wire_speed:%d", wire_speed);

}