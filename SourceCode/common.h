#ifndef COMMON_H
#define COMMON_H

// 画面の大きさ
#define SCREEN_W        1920
#define SCREEN_H        1080

#define SCENE_NONE   0 //シーンなし
#define SCENE_TITLE  1 //タイトル
#define SCENE_GAME   2 //ゲーム
#define SCENE_RESULT 3 //リザルト


// マクロ
#define ToRadian( x )   DirectX::XMConvertToRadians( x )
#define ToDegree( x )   DirectX::XMConvertToDegrees( x )
#define PI              DirectX::XM_PI


extern int curScene;
extern int nextScene;


#endif // !COMMON_H
