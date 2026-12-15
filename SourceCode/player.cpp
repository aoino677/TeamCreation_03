#include "player.h"
#include "camera.h"
#include "cursor.h"
#include "mapchip.h"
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
float min_rope = 5.0f;              //巻き取りの最小長さ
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
float wire_out_speed;                //支点から離れる向きの速さ（描画の伸び量にも流用）

bool wire_dash = false;

//壁との当たり判定
float step = 5.0f;
float check_x = player.pos.x;
float check_y = player.pos.y;
bool hit_wall = false;

void player_wire_render();

void player_init()
{
	afterimage_init();

	player_state = 0;
	spin_angle = 0.0f;
	is_moving = false;
	is_jumping = false;
	is_hooking = false;
	wire_dash = false;
	wire_out_speed = 0.0f;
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
		player.scale = { PLAYER_SCALE, PLAYER_SCALE};
		player.texSize = { PLAYER_TEX_W, PLAYER_TEX_H };
		player.pivot = { 64, 64 };
		player.color = { 0, 0, 0, 1 };
		player.act = PLAYER_IDLE;

		player_state++;
		break;

	case 2:
		//カーソルの位置
		cursor_pos.x = static_cast<float>(getCursorPosX()) + camera.x;
		cursor_pos.y = static_cast<float>(getCursorPosY()) + camera.y;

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
	player_start_speed = PLYER_START_SPEED;
	player_accel = PLYER_ACCEL;
	player_max_speed = PLYER_MAX_SPEED;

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
	//右クリックを押している間
	if (STATE(0) & PAD_START)
	{
		//ワイヤー操作中は慣性を解除
		is_wire_inertia = false;

		//ダッシュ用の速度パラメータの読み込み
		wire_start_speed = WIRE_START_SPEED;
		wire_accel = WIRE_ACCEL;
		wire_max_speed = WIRE_MAX_SPEED;

		//ワイヤーを刺していない状態
		if (!is_hooking)
		{
			//プレイヤーからカーソルまでの距離を計算
			wire_dx = cursor_pos.x - player.pos.x;
			wire_dy = cursor_pos.y - player.pos.y;
			wire_dist = sqrtf(wire_dx * wire_dx + wire_dy * wire_dy);

			//ゼロ除算防止と最大射程かをチェック
			if (wire_dist > 0.0001f && wire_dist <= WIRE_MAX_LENGTH)
			{
				//距離を正規化(長さ1)に
				wire_dir_x = wire_dx / wire_dist;
				wire_dir_y = wire_dy / wire_dist;

				hit_wall = true;
				
				////プレイヤー位置からカーソル方向へstep(5.0f)ずつ進めて壁・天井との交点を探す
				for (float d = 0.0f; d <= wire_dist; d += step)
				{
					check_x = player.pos.x + wire_dir_x * d;
					check_y = player.pos.y + wire_dir_y * d;

					//checkがsquare内に入ったら当たった点とする
					/*if (check_x >= posX_square && check_x <= posX_square + LengthX_square &&
						check_y >= posY_square + 20.0f && check_y <= posY_square + LengthY_square)
					{
						hit_wall = true;
						break;
					}*/
				}

				//壁・天井にヒットした場合
				if (hit_wall)
				{
					is_hooking = true;
					is_jumping = false;
					player.angle = 0.0f;
					wire_out_speed = 0.0f; 

					//最初に当たった座標をアンカーとして保存
					wire_anchor_x = check_x;
					wire_anchor_y = check_y;

					//アンカーがある方向へプレイヤーの左右の向きを合わせる
					if (player.pos.x < wire_anchor_x)
						player.scale.x = 1.0f;
					else if (player.pos.x > wire_anchor_x)
						player.scale.x = -1.0f;

					//プレイヤーからアンカーまでの距離を初期ロープにする
					wire_length_x = wire_anchor_x - player.pos.x;
					wire_length_y = wire_anchor_y - player.pos.y;
					wire_length = sqrtf(wire_length_x * wire_length_x + wire_length_y * wire_length_y);
					if (wire_length < min_rope)
						wire_length = min_rope;

					//振り子・ダッシュの初期状態をセット
					player_wire_moveSpeed = player.moveSpeed;
					player_wire_jumpSpeed = player.jumpSpeed;
					wire_speed = 0.0f;
					wire_dash = false;
				}
			}
		}

		//ワイヤーが刺さっている状態
		if (is_hooking)
		{
			//ワイヤーアクション中のアニメーションへ切り替え
			if (player.act != PLAYER_WIRE && player.act != PLAYER_WIRE_MAIN)
				player.act = PLAYER_WIRE;

			//カーソル位置を保存して高速自動ダッシュ開始

			if (TRG(0) & PAD_TRG4)
			{
				hook_target_x = cursor_pos.x;
				hook_target_y = cursor_pos.y;
				
				wire_dx = hook_target_x - player.pos.x;
				wire_dy = hook_target_y - player.pos.y;
				wire_dist = sqrtf(wire_dx * wire_dx + wire_dy * wire_dy);
				
				if (wire_dist > min_rope)
				{
					wire_speed = wire_start_speed * 3.0f;
					wire_dash = true;
				}

			}

			//重力を加える
			player_wire_jumpSpeed += GRAVITY;

			//左右入力でブランコのように揺れの勢いを加算
			if (STATE(0) & PAD_RIGHT)
				player_wire_moveSpeed += swing_push;
			else if (STATE(0) & PAD_LEFT)
				player_wire_moveSpeed -= swing_push;

			//速度を反映した仮の次座標を計算
			wire_next_x = player.pos.x + player_wire_moveSpeed;
			wire_next_y = player.pos.y + player_wire_jumpSpeed;

			//アンカーから仮座標までのベクトルと距離
			wire_dx = wire_next_x - wire_anchor_x;
			wire_dy = wire_next_y - wire_anchor_y;
			wire_dist = sqrtf(wire_dx * wire_dx + wire_dy * wire_dy);

			if (wire_dist > 0.0001f)
			{
				//アンカーからプレイヤーへの単位ベクトル
				wire_dir_x = wire_dx / wire_dist;
				wire_dir_y = wire_dy / wire_dist;

				//ロープの長さを超えたら円周上へ戻し、外向き速度成分を打ち消す
				if (wire_dist > wire_length)
				{
					//ロープの長さ(半径)の円周上の座標を計算
					wire_next_x = wire_anchor_x + wire_dir_x * wire_length;
					wire_next_y = wire_anchor_y + wire_dir_y * wire_length;

					//超過分に応じて少し支点側へ引き戻す
					wire_pull = (wire_dist - wire_length) * 0.5f;
					wire_next_x = wire_next_x - wire_dir_x * wire_pull;
					wire_next_y = wire_next_y - wire_dir_y * wire_pull;

					//ロープから離れる向きの速度だけをなくす
					float out_vel = player_wire_moveSpeed * wire_dir_x + player_wire_jumpSpeed * wire_dir_y;
					if (out_vel > 0.0f)
					{
						player_wire_moveSpeed = player_wire_moveSpeed - out_vel * wire_dir_x;
						player_wire_jumpSpeed = player_wire_jumpSpeed - out_vel * wire_dir_y;
					}
				}
			}

			//勢いをわずかに落とす
			player_wire_moveSpeed *= 0.992f;
			player_wire_jumpSpeed *= 0.992f;

			//計算した位置をプレイヤー座標へ反映
			player.pos.x = wire_next_x;
			player.pos.y = wire_next_y;

			//右クリックで現在カーソル位置へダッシュ
			if (TRG(0) & PAD_TRG4)
			{
				//カーソル位置をターゲットに保存
				hook_target_x = cursor_pos.x;
				hook_target_y = cursor_pos.y;

				wire_dx = hook_target_x - player.pos.x;
				wire_dy = hook_target_y - player.pos.y;
				wire_dist = sqrtf(wire_dx * wire_dx + wire_dy * wire_dy);

				if (wire_dist > min_rope)
				{
					wire_speed = wire_start_speed * 3.0f;
					wire_dash = true;
				}
			}

			//ダッシュ中は加速してターゲットへ進み、残像を更新
			if (wire_dash)
			{
				wire_speed += wire_accel * 4.0f;
				if (wire_speed > 120.0f)
					wire_speed = 120.0f;

				wire_dx = hook_target_x - player.pos.x;
				wire_dy = hook_target_y - player.pos.y;
				wire_dist = sqrtf(wire_dx * wire_dx + wire_dy * wire_dy);

				//目標付近に到達したらダッシュ終了
				if (wire_dist <= min_rope)
				{
					wire_length = min_rope;
					wire_speed = 0.0f;
					wire_dash = false;
					for (int i = 0; i < MAX_AFTERMAGE; i++)
					{
						afterimage_clear[i] = 0;
					}
				}
				else
				{
					wire_dir_x = wire_dx / wire_dist;
					wire_dir_y = wire_dy / wire_dist;

					//通り過ぎないように移動量を残り距離までに制限
					if (wire_speed > wire_dist - min_rope)
						wire_speed = wire_dist - min_rope;

					player.pos.x += wire_dir_x * wire_speed;
					player.pos.y += wire_dir_y * wire_speed;
					wire_length = wire_dist - wire_speed;

					afterimage_update();
					afterimage_add(player.pos.x, player.pos.y);
				}
			}
		}
	}
	else
	{
		//左クリックを離した瞬間、フック中であれば慣性を渡して終了
		if (is_hooking)
		{
			//離したときの勢いを移動速度へ引き継ぐ
			release_boost = 2.0f;
			wire_speed *= 0.01f;
			player.moveSpeed = player_wire_moveSpeed * release_boost * wire_speed;
			player.jumpSpeed = player_wire_jumpSpeed * release_boost * wire_speed;
			is_wire_inertia = true;

			//ワイヤー関連の状態・残像を初期化
			is_hooking = false;
			hit_wall = false;
			wire_out_speed = 0.0f;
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
	if (is_jumping)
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

void player_wire_render()
{
	if (!is_hooking)
	{
		wire_out_speed = 0.0f;
		return;
	}

	//始点
	float sx = player.pos.x - camera.x;
	float sy = player.pos.y - 30.0f - camera.y;

	//終点
	float tx = wire_anchor_x - camera.x;
	float ty = wire_anchor_y - camera.y;

	wire_dx = tx - sx;
	wire_dy = ty - sy;
	wire_dist = sqrtf(wire_dx * wire_dx + wire_dy * wire_dy);

	if (wire_dist <= 0.0001f)
		return;

	wire_dir_x = wire_dx / wire_dist;
	wire_dir_y = wire_dy / wire_dist;

	//伸びる長さを更新
	if (wire_out_speed > wire_dist)
		wire_out_speed = wire_dist;

	if (wire_out_speed < wire_dist)
	{
		wire_out_speed += 120.0f;
		if (wire_out_speed > wire_dist)
			wire_out_speed = wire_dist;
	}

	primitive::line(
		sx,
		sy,
		/*sx + wire_dir_x * wire_out_speed,
		sy + wire_dir_y * wire_out_speed*/
		check_x,
		check_y
	);
}

void player_render()
{
	//仮ワイヤー
	player_wire_render();

	sprite_render(
		sprPlayer,
		player.pos.x - camera.x, player.pos.y - camera.y,
		player.scale.x, player.scale.y,
		player.texPos.x, player.texPos.y,
		player.texSize.x, player.texSize.y,
		player.pivot.x, player.pivot.y,
		player.angle,
		0, 0, 0, 1
	);
	afterimage_render(sprPlayer);

	debug::setString("wire_speed:%.1f", wire_speed);
}