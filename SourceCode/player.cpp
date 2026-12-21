#include "player.h"
#include "enemy.h"
#include "camera.h"
#include "cursor.h"
#include "mapchip.h"
#include "effect_player_afterimage.h"

//プレイヤー本体
OBJ2D player;
Sprite* sprPlayer;                   //プレイヤー画像
int player_state;                    //プレイヤー更新のステート

//通常移動（左右歩行・慣性）
float player_start_speed;            //初期移動速度
float player_accel;                  //移動の加速度
float player_max_speed;              //移動時の最大速度
int move_direction;    // 移動方向（1：右、-1：左、0：なし）

//ワイヤー基本状態・慣性
bool is_hooking;                     //ワイヤーが刺さっているかどうか

float player_wire_moveSpeed = 0.0f;  //ワイヤー振り子のX方向速度
float player_wire_jumpSpeed = 0.0f;  //ワイヤー振り子のY方向速度
float release_boost;                 //ワイヤーを離した瞬間に速度へ掛ける倍率
bool is_wire_inertia = false;        //ワイヤー離脱直後の慣性移動中かどうか

//ワイヤーの支点・リール・振り子計算
float wire_anchor_x = 0.0f;          //ワイヤーの刺さったアンカーのX座標
float wire_anchor_y = 0.0f;          //ワイヤーの刺さったアンカーのY座標

float wire_speed;                    //ワイヤーダッシュ時の現在移動速度
float wire_start_speed;              //ワイヤーダッシュの初期速度
float wire_accel;                    //ワイヤーダッシュの加速度

float min_rope = 5.0f;               //ロープの最小長さ
float swing_push = 0.2f;             //フック中のブランコ加速力

float wire_length = 0.0f;            //現在のロープの長さ
float wire_length_x;                 //初期ロープ算出用のX差分
float wire_length_y;                 //初期ロープ算出用のY差分

float wire_pull;                     //ロープ超過時に支点側へ引き戻す補正量

float wire_next_x;                   //振り子計算用の仮の次X座標
float wire_next_y;                   //振り子計算用の仮の次Y座標

float wire_dist;                     //2点間の距離
float wire_dx;                       //2点間のX距離
float wire_dy;                       //2点間のY距離
float wire_dir_x;                    //正規化したX方向ベクトル
float wire_dir_y;                    //正規化したY方向ベクトル

bool wire_dash;                      //ワイヤーで支点へ向かってダッシュ中かどうか

//ジャンプ・空中回転
int spin_dir = 0;                    //ジャンプ回転の向き
float full_circle;                   //1回転のラジアン値
float spin_angle;                    //現在の累積回転角度（向き込み）
float angle_step;                    //1フレームごとの回転角度ステップ
float spun_angle;                    //回転した合計角度の絶対量
bool is_jumping;                     //ジャンプ中かどうか

//ワイヤー到達判定・敵ヒット管理
float step = 5.0f;                   //ワイヤー判定を前進させる刻み幅
float check_x;                       //判定チェック中の現在X座標
float check_y;                       //判定チェック中の現在Y座標
bool hit;                            //ワイヤーの判定ラインが何かに当たったか
bool hit_enemy;                      //ワイヤーが敵にヒットしたか
int hit_enemy_idx;                   //ワイヤーがヒットした敵の配列インデックス

void player_init()
{
	afterimage_init();

	player_state = 0;
	spin_angle = 0.0f;
	is_jumping = false;
	is_hooking = false;
	wire_dash = false;
	hit = false;
	hit_enemy = false;
	hit_enemy_idx = -1;
	move_direction = 0;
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
		VECTOR2 cursorPos = { static_cast<float>(getCursorPosX()), static_cast<float>(getCursorPosY()) };

		player_move();     //移動
		player_jump();     //ジャンプ
		player_wire();     //ワイヤー
		player_act();      //アニメーション

		camera_update(player.pos.x, player.pos.y);   //カメラ

		static int cool = 0; //連続ヒット間隔のタイマー（0ならヒット可能）
		if (cool > 0) cool--; //毎フレーム減らす

		int hit_idx = -1; //当たった敵の番号を受け取る変数
		
		//ワイヤーダッシュ中 かつ クール終了 かつ 四角判定に重なったらダメージ
		if (wire_dash && cool == 0 && player_vs_enemy_box(player, 50.0f, 70.0f, hit_idx))
		{
			enemy_damage(hit_idx, 1); // 敵に1ダメージ
			cool = 6; // 約0.1秒ごとに連続ヒットさせる（0にすると毎フレームヒット）
		}

		break;
	}
}

void player_move()
{
	player_start_speed = PLYER_START_SPEED;
	player_accel = PLYER_ACCEL;
	player_max_speed = PLYER_MAX_SPEED;

	//キー入力状態
	bool right = (STATE(0) & PAD_RIGHT);
	bool left = (STATE(0) & PAD_LEFT);

	// 先に押した方向を記憶する
	if (right && !left)
	{
		move_direction = 1;
	}
	else if (left && !right)
	{
		move_direction = -1;
	}

	// 両方押している場合は、move_directionを維持する
	// どちらも押していない場合
	else if (!right && !left)
	{
		move_direction = 0;
	}

	bool both_pressed = right && left;

	//加速と最高速度を設定
	float accel = player_accel;
	float max_speed = player_max_speed;
	float start_speed = player_start_speed;

	//両方押している場合は速度を半分にする
	if (both_pressed)
	{
		accel *= 0.5f;
		max_speed *= 0.5f;
		start_speed *= 0.5f;
	}

	//右
	if (move_direction == 1)
	{
		is_wire_inertia = false;

		if (!is_jumping && !is_hooking)
		{
			if (player.act != PLAYER_RUN && player.act != PLAYER_RUN_MAIN)
				player.act = PLAYER_RUN;
		}

		if (player.moveSpeed <= 0.0f)
			player.moveSpeed = start_speed;
		else
			player.moveSpeed += accel;

		if (player.moveSpeed > max_speed)
			player.moveSpeed = max_speed;
	}

	//左
	else if (move_direction == -1)
	{
		is_wire_inertia = false;

		if (!is_jumping && !is_hooking)
		{
			if (player.act != PLAYER_RUN && player.act != PLAYER_RUN_MAIN)
				player.act = PLAYER_RUN;
		}

		if (player.moveSpeed >= 0.0f)
			player.moveSpeed = -start_speed;
		else
			player.moveSpeed -= accel;

		if (player.moveSpeed < -max_speed)
			player.moveSpeed = -max_speed;
	}

	//移動していない場合
	else
	{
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

	//背景の外側にいけないようにする
	{
		if (player.pos.x < 0.0f + player.pivot.x)
		{
			player.pos.x = 0.0f + player.pivot.x;
			player.moveSpeed = 0.0f;
		}
		else if (player.pos.x > 7680.0f - player.pivot.x)
		{
			player.pos.x = 7680.0f - player.pivot.x;
			player.moveSpeed = 0.0f;
		}

		if (player.pos.y < 0.0f + player.pivot.y)
		{
			player.pos.y = 0.0f + player.pivot.y;
			player.moveSpeed = 0.0f;
		}
		else if (player.pos.y > 4320.0f - player.pivot.y)
		{
			player.pos.y = 4320.0f - player.pivot.y;
			player.moveSpeed = 0.0f;
		}
	}
	
}

void player_wire()
{
	//ダッシュ用の速度パラメータの読み込み
	wire_start_speed = WIRE_START_SPEED;
	wire_accel = WIRE_ACCEL;

	//右クリックを押している間
	if (STATE(0) & PAD_START)
	{
		//ワイヤー操作中は慣性を解除
		is_wire_inertia = false;

		//ワイヤーを刺していない状態
		if (!is_hooking)
		{
			//プレイヤーからカーソルまでの距離を計算
			wire_dx = cursor.pos.x - player.pos.x;
			wire_dy = cursor.pos.y - player.pos.y;
			wire_dist = sqrtf(wire_dx * wire_dx + wire_dy * wire_dy);

			//ゼロ除算防止と最大射程かをチェック
			if (wire_dist > 0.0001f && wire_dist <= WIRE_MAX_LENGTH)
			{
				//距離を正規化(長さ1)に
				wire_dir_x = wire_dx / wire_dist;
				wire_dir_y = wire_dy / wire_dist;

				hit = false;
				hit_enemy = false;
				hit_enemy_idx = -1;

				//プレイヤー位置からカーソル方向へstep(5.0f)ずつ進めて壁・天井との交点を探す
				for (float d = 0.0f; d <= wire_dist; d += step)
				{
					check_x = player.pos.x + wire_dir_x * d;
					check_y = player.pos.y + wire_dir_y * d;

					//四角形に当たったかどうか判定
					for (int i = 0; i < SQUARE_MAX; ++i)
					{
						if (wire_vs_rect(square[i], check_x, check_y))
						{
							hit = true;
							camera_shake(10, 10);
							break;
						}
					}
					for (int i = 0; i < RECTANGLE_MAX; ++i)
					{
						if (wire_vs_rect(rectangle[i], check_x, check_y))
						{
							hit = true;
							camera_shake(10, 10);
							break;
						}
					}
					
					//ワイヤーと敵の当たり判定
					if (player_vs_enemy(check_x, check_y, hit_enemy_idx))
					{
						hit = true;
						hit_enemy = true;
						camera_shake(10, 10);
						break;
					}
				}

				//壁・天井にヒットした場合
				if (hit)
				{
					is_hooking = true;
					is_jumping = false;
					player.angle = 0.0f;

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
			//刺さった時のカメラシェイク
		
			
			//敵にヒットした場合
			if (hit_enemy && hit_enemy_idx >= 0 && hit_enemy_idx < ENEMY_MAX)
			{
				wire_anchor_x = enemy[hit_enemy_idx].pos.x + 20;
				wire_anchor_y = enemy[hit_enemy_idx].pos.y + 48;
			}

			//ワイヤーアクション中のアニメーションへ切り替え
			if (player.act != PLAYER_WIRE && player.act != PLAYER_WIRE_MAIN)
				player.act = PLAYER_WIRE;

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
				wire_dx = wire_anchor_x - player.pos.x;
				wire_dy = wire_anchor_y - player.pos.y;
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
				wire_speed += wire_accel;
				if (wire_speed > WIRE_MAX_SPEED)
					wire_speed = WIRE_MAX_SPEED;

				wire_dx = wire_anchor_x - player.pos.x;
				wire_dy = wire_anchor_y - player.pos.y;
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

					//残像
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
			hit = false;
			hit_enemy = false;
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
	// 向いている方向
	if (move_direction == 1)
		player.scale.x = 1.0f;
	else if (move_direction == -1)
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
		primitive::line(player.pos.x - camera.x, player.pos.y - camera.y, wire_anchor_x - camera.x, wire_anchor_y - camera.y);

	//プレイヤー描画
	sprite_render(
		sprPlayer,
		player.pos.x - camera.x, player.pos.y - camera.y,
		player.scale.x, player.scale.y,
		player.texPos.x, player.texPos.y,
		player.texSize.x, player.texSize.y,
		player.pivot.x, player.pivot.y,
		player.angle,
		player.color.x, player.color.y, player.color.z, player.color.w);

	//残像描画
	afterimage_render(sprPlayer);
}