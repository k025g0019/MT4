#pragma once

#include "../math/Vector2.h"

// 画面座標の2次ベジェ曲線。位置・接線の計算と道の描画を担当する。
class BezierRoad {
public:
	struct Settings {
		Vector2 p0 = {200.0f, 570.0f};
		Vector2 p1 = {800.0f, 70.0f};
		Vector2 p2 = {1080.0f, 570.0f};
		float halfWidth = 26.0f;
		int segmentCount = 100;
	};

	void Initialize(const Settings& settings);
	void Draw() const;
	Vector2 GetPosition(float t) const;
	Vector2 GetDerivative(float t) const;

private:
	Settings settings_;
};
