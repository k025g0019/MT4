#include "Vector2.h"

#include <cmath>

Vector2 Add(const Vector2& v1, const Vector2& v2) { return {v1.x + v2.x, v1.y + v2.y}; }

Vector2 Subtract(const Vector2& v1, const Vector2& v2) { return {v1.x - v2.x, v1.y - v2.y}; }

Vector2 Multiply(float scalar, const Vector2& v) { return {scalar * v.x, scalar * v.y}; }

float Length(const Vector2& v) { return std::sqrt(v.x * v.x + v.y * v.y); }

Vector2 Normalize(const Vector2& v) {
	const float length = Length(v);
	if (length < 1e-6f) {
		return {0.0f, 0.0f};
	}
	return Multiply(1.0f / length, v);
}
