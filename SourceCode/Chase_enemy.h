#pragma once

#include "all.h"

#define BEAM_WIDTH           30.0f     // ビームの横幅
#define BEAM_HEIGHT          1080.0f   // ビームの縦幅（1080px）
#define PLAYER_HIT_HALF_W    32.0f     // プレイヤーの当たり判定の横半幅
#define ENEMY_START_X        (-600.0f) // 初期X座標（画面左外）
#define ENEMY_CHASE_SPEED    14.0f     // プレイヤーが遅いときに迫る基本速度
#define ENEMY_SURGE_SPEED    22.0f     // 大きく引き離されたときの追い上げ速度
#define ENEMY_MIN_X          (-450.0f) // 画面左外まで下がる限界
#define ENEMY_MAX_X          300.0f    // 敵のX座標上限（300以上は行かない）
#define ENEMY_WOBBLE_AMP     4.0f      // 迫ったときの細かな揺れ幅

extern OBJ2D chase_enemy;

void chase_enemy_init();
void chase_enemy_deinit();
void chase_enemy_update();
void chase_enemy_render();

void chase_enemy_move();
bool is_hit_chase_enemy();