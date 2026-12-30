#pragma once

#include "../math/Vector2.h"

class BezierRoad;

// 同じ道を、走破時間指定または速さ指定で走る車。
class CurveCar {
public:
	enum class MovementMode { Duration, ConstantSpeed };
	struct Settings {
		MovementMode mode = MovementMode::Duration;
		float duration = 3.0f;
		float speed = 350.0f;
		float frontLength = 20.0f;
		float backLength = 12.0f;
		float halfWidth = 12.0f;
		unsigned int color = 0xFFFFFFFF;
	};

	// 道はシーンが所有する。車を使っている間は道も生存させておく。
	void Initialize(const BezierRoad& road, const Settings& settings);
	void Update(float deltaTime);
	void Draw() const;
	void SetSpeed(float speed);
	float GetSpeed() const { return settings_.speed; }
	float GetT() const { return t_; }
	float GetMeasuredSpeed() const { return measuredSpeed_; }
	float GetDerivativeLength() const;
	bool HasSpeedMeasurement() const { return hasSpeedMeasurement_; }

private:
	const BezierRoad* road_ = nullptr;
	Settings settings_;
	Vector2 position_ = {};
	Vector2 prevPosition_ = {};
	float t_ = 0.0f;
	float measuredSpeed_ = 0.0f;
	bool hasSpeedMeasurement_ = false;
};
