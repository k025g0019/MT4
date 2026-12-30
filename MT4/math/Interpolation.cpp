#include "Interpolation.h"

float Lerp(float p, float q, float t) {
	// 「現在地から目標へ、差の t 割だけ近づける」という見方で実装する
	return p + t * (q - p);
}

Vector2 Lerp(const Vector2& p, const Vector2& q, float t) { return Add(p, Multiply(t, Subtract(q, p))); }

Vector3 Lerp(const Vector3& p, const Vector3& q, float t) {
	return {Lerp(p.x, q.x, t), Lerp(p.y, q.y, t), Lerp(p.z, q.z, t)};
}

Vector2 Bezier(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t) {
	// 隣り合う制御点を補間し、その結果をさらに補間する。
	return Lerp(Lerp(p0, p1, t), Lerp(p1, p2, t), t);
}

Vector2 BezierDerivative(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t) {
	return Add(Multiply(2.0f * (1.0f - t), Subtract(p1, p0)), Multiply(2.0f * t, Subtract(p2, p1)));
}
