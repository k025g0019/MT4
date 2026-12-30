#pragma once

#include "Vector2.h"
#include "Vector3.h"

/// <summary>
/// 線形補間 : p' = p + t * (q - p)
/// </summary>
/// <param name="p">現在地</param>
/// <param name="q">目標</param>
/// <param name="t">補間割合</param>
float Lerp(float p, float q, float t);
Vector2 Lerp(const Vector2& p, const Vector2& q, float t);
Vector3 Lerp(const Vector3& p, const Vector3& q, float t);

// 2次ベジェ曲線の位置と、パラメータtに対する接線ベクトル。
// 接線の長さは、tを1増やすあたりの距離を表す。
Vector2 Bezier(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t);
Vector2 BezierDerivative(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t);
