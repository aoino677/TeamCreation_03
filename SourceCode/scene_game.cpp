#include "all.h"
#include "player.h"
#include "background.h"
#include "terrain.h"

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
	terrain_init();
	player_init();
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
		terrain_update();
		player_update();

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
	terrain_render(); 
	player_render();
}

//--------------------------------------
//  終了処理
//--------------------------------------
void game_deinit()
{
	BackGround_deinit();
	terrain_deinit();
	player_deinit();
}
