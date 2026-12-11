#include "all.h"
#include "player.h"
#include "background.h"
#include "terrain.h"
#include "chase_enemy.h"
#include "enemy.h"
#include "cursor.h"
#include "mapchip.h"
#include "camera.h"

//------< 定数 >----------------------------------------------------------------


//------< 変数 >----------------------------------------------------------------
int game_state = 0;     // 状態
int game_timer = 0;     // タイマー


int timer = 0;


//--------------------------------------
//  初期設定
//--------------------------------------
void game_init()
{
	game_state = 0;
	game_timer = 0;

	//それぞれのinit
	BackGround_init();
	//terrain_init();
	square_init();
	player_init();
	//enemy_init();
	cursor_init();
	camera_init();
}

//--------------------------------------
//  更新処理
//--------------------------------------
void game_update()
{
	switch (game_state)
	{
	case 0:
		//////// 初期設定 ////////

		game_state++;
		/*fallthrough*/
	case 1:
		//////// パラメータの設定 ////////

		// ブレンドモードの設定
		GameLib::setBlendMode(Blender::BS_ALPHA);

		game_state++;
		/*fallthrough*/
	case 2:
		//////// 通常時 ////////
		++timer;
		
	    BackGround_update();
		//terrain_update();
		player_update(); 
	    //chase_enemy_update();
		//enemy_update();
		cursor_update();
		square_update();
		break;
	}

	game_timer++;
}

//--------------------------------------
//  描画処理
//--------------------------------------
void game_render()
{
	BackGround_render();
	//terrain_render(); 
	square_render();
	player_render();
	//chase_enemy_render();
	//enemy_render();
	cursor_render();
}

//--------------------------------------
//  終了処理
//--------------------------------------
void game_deinit()
{
    BackGround_deinit();
	terrain_deinit();
	player_deinit();
	//chase_enemy_deinit();
	//enemy_deinit();
	cursor_deinit();
	square_deinit();
}
