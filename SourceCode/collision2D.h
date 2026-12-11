#pragma once

#include "all.h"
#include "../GameLib/game_lib.h"

class Collision2D
{
public:
	// 矩形（四角形）同士の当たり判定
	static bool rect_vs_rect(
		const VECTOR2& pos1, 
		const VECTOR2& length1, 
		const VECTOR2& pos2, 
		const VECTOR2& length2);

	// 点が四角形の内部にあるか判定
	static bool point_in_rect(
		const VECTOR2& point_pos,
		const VECTOR2& rect_pos,
		const VECTOR2& rect_length);
};
