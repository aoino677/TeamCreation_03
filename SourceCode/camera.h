#pragma once

#include "all.h"
#define CAMERA_LEFT   (camera.x) 
#define CAMERA_RIGHT  (camera.x + SCREEN_W)
#define CAMERA_TOP    (camera.y)
#define CAMERA_BOTTOM (camera.y + SCREEN_H)

struct Camera
{
	float x = 0.0f;
	float y = 0.0f;

	float deadLeft = 0.0f;
	float deadRight = 0.0f;
	float deadTop = 0.0f;
	float deadBottom = 0.0f;

	VECTOR2 smooth{};

	//画面シェイクさせるために使用
	int shakeTimer;
	float shakePower;
	float shakeX;
	float shakeY;
};

extern Camera camera;
extern bool cameraLock;
void camera_init();
void camera_update(float playerX, float playerY);
void camera_shake(int time, float power);
