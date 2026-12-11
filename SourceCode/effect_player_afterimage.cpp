#include "effect_player_afterimage.h"
#include "player.h"
#include "camera.h"



bool afterimage_exist[MAX_AFTERMAGE] = { false };
float afterimage_pos_x[MAX_AFTERMAGE] = { 0 };
float afterimage_pos_y[MAX_AFTERMAGE] = { 0 };
float afterimage_clear[MAX_AFTERMAGE] = { 0 };

void afterimage_init()
{
    for (int i = 0; i < MAX_AFTERMAGE; i++)
    {
        afterimage_exist[i] = false;
        afterimage_pos_x[i] = 0;
        afterimage_pos_y[i] = 0;
        afterimage_clear[i] = 0;
    }
}

void afterimage_add(float x, float y)
{
    for (int i = 0; i < MAX_AFTERMAGE; i++)
        if (!afterimage_exist[i])
        {
            afterimage_exist[i] = true;
            afterimage_pos_x[i] = x;
            afterimage_pos_y[i] = y;
            afterimage_clear[i] = 0.5f;
            break;
        }
}

void afterimage_update()
{
    for (int i = 0; i < MAX_AFTERMAGE; i++)
    {
        if (!afterimage_exist[i])
            continue;

        //消えるスピード
        afterimage_clear[i] += -0.05f;

        if (afterimage_clear[i] < 0.0f)
            afterimage_exist[i] = false;


    }
}

void afterimage_render(Sprite* spr)
{
    if (spr == nullptr) return;



    for (int i = 0; i < MAX_AFTERMAGE; i++)
    {
        if (!afterimage_exist[i]) continue;

        sprite_render(
            spr,
            afterimage_pos_x[i] - camera.x,
            afterimage_pos_y[i] - camera.y,
            PLAYER_SCALE, PLAYER_SCALE,
            0, 128 * 6,
            PLAYER_TEX_W, PLAYER_TEX_H,
            PLAYER_PIVOT_X, PLAYER_PIVOT_Y,
            0,
            1.0f, 1.0f, 1.0f, afterimage_clear[i]);
    }

}