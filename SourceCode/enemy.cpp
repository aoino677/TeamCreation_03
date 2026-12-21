#include "enemy.h"
#include "player.h"
#include "camera.h"
#include "background.h"
#include "collision2D.h"
#include "cursor.h"

OBJ2D enemy[ENEMY_MAX];
int enemy_max_hp[ENEMY_MAX]; // 各敵の最大HP

//画像
Sprite* sprEnemySoldierL;                    //兵隊画像（歩み1）
Sprite* sprEnemySoldierR;

//state
int enemy_state;
int difficulty = 1;

VECTOR2 pos;
VECTOR2 size;

void enemy_init()
{
	enemy_state = 0;
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		enemy_max_hp[i] = 0;
	}
}

void enemy_deinit()
{
	safe_delete(sprEnemySoldierL);
	safe_delete(sprEnemySoldierR);
}

void enemy_update()
{
	switch (enemy_state)
	{
	case 0:
		//画像読み込み
		sprEnemySoldierL = sprite_load(L"Data/Images/soldierL.png");
		sprEnemySoldierR = sprite_load(L"Data/Images/soldierR.png");

		enemy_state++;
		break;

	case 1:
		//初期設定
		for (int i = 0; i < ENEMY_MAX; i++)
		{
			enemy[i].pos = { 200.0f * i, 650.0f };//位置
			enemy[i].scale = { 0.5, 0.5 };        //スケール
			enemy[i].texPos = { 0, 0 };           //画像位置
			enemy[i].texSize = { 80, 192 };       //画像サイズ
			enemy[i].pivot = { 0, 0 };            //基準点
			enemy[i].color = { 1, 1, 1, 1 };      //色

			int hp = 1;
			float speed = 0.0f;
			int attack = 1;
			get_enemy_status_by_difficulty(ENEMY_TYPE_SOLDIER, hp, speed, attack);
			enemy[i].hp = hp;
			enemy_max_hp[i] = hp;
		}

		enemy_state++;
		break;

	case 2:
		enemy_move();
		break;
	}
}

void enemy_move()
{
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		if (enemy[i].hp <= 0) continue; // 倒れた敵は動かさない
		enemy[i].pos.x++;
	}
}

//難易度ごとのHP・スピード・攻撃力
void get_enemy_status_by_difficulty(int type, int& hp, float& speed, int& attack)
{
	//EASY
	if (difficulty == 0)
	{
		if (type == ENEMY_TYPE_SOLDIER) { hp = 2; speed = 3.8f; attack = 1; }
	}
	//NORMAL
	else if (difficulty == 1)
	{
		if (type == ENEMY_TYPE_SOLDIER) { hp = 1; speed = 8.0f; attack = 1; }
	}
	//HARD
	else if (difficulty == 2)
	{
		if (type == ENEMY_TYPE_SOLDIER) { hp = 5; speed = 8.0f; attack = 2; }
	}
}

//プレイヤーと敵の当たり判定（ワイヤー先端用）
bool player_vs_enemy(float x, float y, int& hit_idx)
{
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		if (enemy[i].hp <= 0) continue; // 倒れた敵にはワイヤーを刺さない

		//敵の当たり判定の左上座標
		pos.x = enemy[i].pos.x - (enemy[i].pivot.x * fabsf(enemy[i].scale.x));
		pos.y = enemy[i].pos.y - (enemy[i].pivot.y * fabsf(enemy[i].scale.y));

		//敵の横幅と高さ
		size.x = enemy[i].texSize.x * fabsf(enemy[i].scale.x);
		size.y = enemy[i].texSize.y * fabsf(enemy[i].scale.y);

		//ワイヤーの座標が敵の範囲内に入っているか判定
		if (x >= pos.x - 20 &&
			x <= pos.x + size.x + 20 &&
			y >= pos.y - 20 &&
			y <= pos.y + size.y + 20)
		{
			//当たった敵の番号を保存
			hit_idx = i;
			return true;
		}
	}

	return false;
}

void enemy_damage(int idx, int damage)
{
	//範囲外やすでに倒れている敵は処理しない
	if (idx < 0 || idx >= ENEMY_MAX || enemy[idx].hp <= 0) return;

	enemy[idx].hp -= damage;                 //ダメージ分を減らす
	if (enemy[idx].hp < 0) enemy[idx].hp = 0; //マイナスにならないよう下限を0にする
}

bool player_vs_enemy_box(const OBJ2D& pl, float halfW, float halfH, int& hit_idx)
{
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		if (enemy[i].hp <= 0) continue; //倒れている敵は判定しない

		//pos同士のX/Y差が指定した半分の幅・高さ以内なら重なっているとみなす
		if (fabsf(pl.pos.x - enemy[i].pos.x) <= halfW &&
			fabsf(pl.pos.y - enemy[i].pos.y) <= halfH)
		{
			hit_idx = i; //当たった敵の番号を返す
			return true;
		}
	}
	return false;
}

void enemy_hp_render(int i)
{
	if (i < 0 || i >= ENEMY_MAX) return;
	if (enemy[i].hp <= 0 || enemy_max_hp[i] <= 0) return;

	float render_y = enemy[i].pos.y;

	// HP割合
	float hp_rate = (float)enemy[i].hp / (float)enemy_max_hp[i];
	if (hp_rate < 0.0f) hp_rate = 0.0f;
	if (hp_rate > 1.0f) hp_rate = 1.0f;

	float bar_width = 80.0f * hp_rate;
	float bar_pos_y = render_y - 30.0f;

	// 背景と現在HPゲージ（1体分のみ描画）
	primitive::rect(enemy[i].pos.x - 20.0f - camera.x, bar_pos_y - camera.y, 80.0f, 10.0f, 0, 0, 0, 1, 0, 0);
	primitive::rect(enemy[i].pos.x - 20.0f - camera.x, bar_pos_y - camera.y, bar_width, 10.0f, 0, 0, 0, 0, 1, 0);
}

void enemy_render()
{
	for (int i = 0; i < ENEMY_MAX; i++)
	{
		if (enemy[i].hp <= 0) continue; //倒れた敵は描画しない

		enemy_hp_render(i);

		//敵の当たり判定の左上座標
		pos.x = enemy[i].pos.x - (enemy[i].pivot.x * fabsf(enemy[i].scale.x));
		pos.y = enemy[i].pos.y - (enemy[i].pivot.y * fabsf(enemy[i].scale.y));

		//敵の横幅と高さ
		size.x = enemy[i].texSize.x * fabsf(enemy[i].scale.x);
		size.y = enemy[i].texSize.y * fabsf(enemy[i].scale.y);

		//当たり判定を描画
		float left = (pos.x - 20.0f) - camera.x;
		float top = (pos.y - 20.0f) - camera.y;
		float width = size.x + 40.0f;
		float height = size.y + 40.0f;

		primitive::rect(left, top, width, height);

		sprite_render(
			sprEnemySoldierL,
			enemy[i].pos.x - camera.x, enemy[i].pos.y - camera.y,
			enemy[i].scale.x, enemy[i].scale.y,
			0, 0,
			enemy[i].texSize.x, enemy[i].texSize.y,
			enemy[i].pivot.x, enemy[i].pivot.y,
			enemy[i].angle);
	}
}