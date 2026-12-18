#pragma once
#include "all.h"

#define BACKGROUND_TEX_X			(7680)
#define BACKGROUND_TEX_Y			(4320)

#define BACKGROUND_SPEED (30.0f) // ”wŒi‚ÌˆÚ“®‘¬“x

void BackGround_init();
void BackGround_update();
void BackGround_render();
void BackGround_deinit();

extern float background_x;