#include "collision2D.h"

// 矩形（四角形）同士の当たり判定
bool Collision2D::rect_vs_rect(
	const VECTOR2& pos1, const VECTOR2& length1,
	const VECTOR2& pos2, const VECTOR2& length2)
{
	// X方向とY方向の両方で重なっているか確認
	// 4つの条件をすべて満たせば当たり
	return (pos1.x + length1.x >= pos2.x
		&& pos1.x <= pos2.x + length2.x
		&& pos1.y + length1.y >= pos2.y
		&& pos1.y <= pos2.y + length2.y);
}

// 点が四角形の内部にあるか判定
bool Collision2D::point_in_rect(
	const VECTOR2& point_pos,
	const VECTOR2& rect_pos,
	const VECTOR2& rect_length)
{
	// 点を大きさ0の四角形として扱い
	// 四角形同士の当たり判定を利用する
	return rect_vs_rect(point_pos, { 0,0 }, rect_pos, rect_length);
}