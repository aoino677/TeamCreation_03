#pragma once
#include "all.h"

#define SQUARE_SCALE_X				(1.0f)
#define SQUARE_SCALE_Y				(1.0f)
#define SQUARE_TEX_X					(640)
#define SQUARE_TEX_Y					(640)
#define SQUARE_PIVOT_X				(0)
#define SQUARE_PIVOT_Y				(0)

void square_init();
void square_update();
void square_render();
void square_deinit();

void player_vs_square();
void cursor_vs_square();

extern float posX_square;
extern float posY_square;
extern float LengthX_square;
extern float LengthY_square;