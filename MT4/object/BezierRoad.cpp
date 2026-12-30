#include "BezierRoad.h"

#include "../math/Interpolation.h"

#include <Novice.h>
#include <algorithm>

namespace {
void DrawLine(const Vector2& from, const Vector2& to, unsigned int color) {
	Novice::DrawLine(static_cast<int>(from.x), static_cast<int>(from.y), static_cast<int>(to.x), static_cast<int>(to.y), color);
}
} // namespace

void BezierRoad::Initialize(const Settings& settings) {
	settings_ = settings;
	settings_.halfWidth = (std::max)(settings_.halfWidth, 0.0f);
	settings_.segmentCount = (std::max)(settings_.segmentCount, 1);
}

Vector2 BezierRoad::GetPosition(float t) const { return Bezier(settings_.p0, settings_.p1, settings_.p2, t); }

Vector2 BezierRoad::GetDerivative(float t) const { return BezierDerivative(settings_.p0, settings_.p1, settings_.p2, t); }

void BezierRoad::Draw() const {
	Vector2 previousCenter = GetPosition(0.0f);
	Vector2 forward = Normalize(GetDerivative(0.0f));
	Vector2 offset = Multiply(settings_.halfWidth, Vector2{-forward.y, forward.x});
	Vector2 previousLeft = Subtract(previousCenter, offset);
	Vector2 previousRight = Add(previousCenter, offset);
	for (int i = 1; i <= settings_.segmentCount; ++i) {
		const float t = static_cast<float>(i) / static_cast<float>(settings_.segmentCount);
		const Vector2 center = GetPosition(t);
		forward = Normalize(GetDerivative(t));
		offset = Multiply(settings_.halfWidth, Vector2{-forward.y, forward.x});
		const Vector2 left = Subtract(center, offset);
		const Vector2 right = Add(center, offset);
		DrawLine(previousLeft, left, WHITE);
		DrawLine(previousRight, right, WHITE);
		DrawLine(previousCenter, center, 0x808080FF);
		previousCenter = center;
		previousLeft = left;
		previousRight = right;
	}
}
