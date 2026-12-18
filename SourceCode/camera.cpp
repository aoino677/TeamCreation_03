//*****************************************************
//      camera
//*****************************************************

//----< インクルード >----------------------------------------
#include "all.h"
#include "background.h"
#include "camera.h"
//------< 定数 >----------------------------------------------
float screenW = SCREEN_W;
float screenH = SCREEN_H;
float centerX;
float centerY;
bool cameraLock = false;
//------< 変数 >----------------------------------------------
Camera camera;
//------------------------------------------------------------
void camera_init()
{
    // プレイヤーの初期位置
    float playerX = 800.0f;
    float playerY = 1000.0f;

    // プレイヤーを画面中央に配置
    camera.x = playerX - SCREEN_W / 2.0f;
    camera.y = playerY - SCREEN_H / 2.0f;

    camera.deadLeft = 40;
    camera.deadRight = 40;
    camera.deadTop = 40;
    camera.deadBottom = 40;

    camera.smooth.x = 0.03f;
    camera.smooth.y = 0.03f;

    // シェイクをリセット
    camera.shakeTimer = 0;
    camera.shakePower = 0;
    camera.shakeX = 0;
    camera.shakeY = 0;
}
//---------------------------------------------------------------------
void camera_update(float playerX, float playerY)
{
    if (curScene != SCENE_TITLE)
    {
        //// カウントダウン中はカメラを動かさない
        //if (!countdown_finished())
        //{
        //    camera.shakeX = 0;
        //    camera.shakeY = 0;
        //    return;
        //}
        centerX = camera.x + screenW / 2.0f;
        centerY = camera.y + screenH / 2.0f;

        // 横方向デッドゾーン
        float distanceX = 0.0f;

        if (playerX < centerX - camera.deadLeft)
        {
            distanceX = (centerX - camera.deadLeft) - playerX;
        }
        else if (playerX > centerX + camera.deadRight)
        {
            distanceX = playerX - (centerX + camera.deadRight);
        }

        // 離れているほど追従速度を上げる
        if (distanceX > 0.0f)
        {
            float smoothX = 0.03f + distanceX * 0.0003f;

            // 追従速度が大きくなりすぎないように制限
            if (smoothX > 0.3f)
            {
                smoothX = 0.3f;
            }

            if (playerX < centerX - camera.deadLeft)
            {
                camera.x -= distanceX * smoothX;
            }
            else
            {
                camera.x += distanceX * smoothX;
            }
        }

        // 縦方向デッドゾーン
        float distanceY = 0.0f;

        if (playerY < centerY - camera.deadTop)
        {
            distanceY = (centerY - camera.deadTop) - playerY;
        }
        else if (playerY > centerY + camera.deadBottom)
        {
            distanceY = playerY - (centerY + camera.deadBottom);
        }

        // 離れているほど追従速度を上げる
        if (distanceY > 0.0f)
        {
            float smoothY = 0.03f + distanceY * 0.0003f;

            // 追従速度が大きくなりすぎないように制限
            if (smoothY > 0.3f)
            {
                smoothY = 0.3f;
            }

            if (playerY < centerY - camera.deadTop)
            {
                camera.y -= distanceY * smoothY;
            }
            else
            {
                camera.y += distanceY * smoothY;
            }
        }
        // 背景の外側にカメラが出ないようにする
             // 左端
        if (camera.x < 0.0f) { camera.x = 0.0f; }
        // 右端
        if (camera.x > BACKGROUND_TEX_X - SCREEN_W) { camera.x = BACKGROUND_TEX_X - SCREEN_W; }
        // 上端
        if (camera.y < 0.0f) { camera.y = 0.0f; }
        // 下端
        if (camera.y > BACKGROUND_TEX_Y - SCREEN_H) { camera.y = BACKGROUND_TEX_Y - SCREEN_H; }
    }
    //======================
    // 画面振動
    //======================
    if (camera.shakeTimer > 0)
    {
        camera.shakeTimer--;

        camera.shakeX = (float)(rand() % ((int)camera.shakePower * 2 + 1))
            - camera.shakePower;

        camera.shakeY = (float)(rand() % ((int)camera.shakePower * 2 + 1))
            - camera.shakePower;

        //少しずつ弱くする
        camera.shakePower *= 0.9f;
    }
    else
    {
        camera.shakeX = 0;
        camera.shakeY = 0;
        camera.shakePower = 0;
    }
}

//-------------------------------------------------------------------------------
void camera_shake(int time, float power)
{
    camera.shakeTimer = time;
    camera.shakePower = power;
}