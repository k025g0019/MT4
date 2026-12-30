#pragma once

/// <summary>
/// 2次元ベクトル
/// </summary>
struct Vector2 {
	float x;
	float y;
};

// 加減算
Vector2 Add(const Vector2& v1, const Vector2& v2);
Vector2 Subtract(const Vector2& v1, const Vector2& v2);

// スカラー倍
Vector2 Multiply(float scalar, const Vector2& v);

// 長さ・正規化（長さ0の場合はゼロベクトルを返す）
float Length(const Vector2& v);
Vector2 Normalize(const Vector2& v);
