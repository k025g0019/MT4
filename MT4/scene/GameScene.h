#pragma once

#include "../object/BezierRoad.h"
#include "../object/CurveCar.h"

// 曲線上の進み方による速さの違いを比較するシーン。
class GameScene {
public:
	void Initialize();
	void Update();
	void Draw();

private:
	static constexpr float kDeltaTime = 1.0f / 60.0f;
	BezierRoad road_;
	CurveCar carA_;
	CurveCar carB_;
};
