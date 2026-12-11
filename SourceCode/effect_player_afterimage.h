#pragma once

#include "all.h"

#define MAX_AFTERMAGE 5

extern float afterimage_clear[MAX_AFTERMAGE];

void afterimage_init();
void afterimage_add(float x, float y);
void afterimage_update();
void afterimage_render(Sprite* spr);
