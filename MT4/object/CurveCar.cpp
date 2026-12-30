#include "CurveCar.h"

#include "BezierRoad.h"

#include <Novice.h>
#include <algorithm>

void CurveCar::Initialize(const BezierRoad& road, const Settings& settings) {
	road_ = &road;
	settings_ = settings;
	SetSpeed(settings.speed);
	t_ = 0.0f;
	position_ = road_->GetPosition(t_);
	prevPosition_ = position_;
	measuredSpeed_ = 0.0f;
	hasSpeedMeasurement_ = false;
}

void CurveCar::SetSpeed(float speed) { settings_.speed = (std::max)(speed, 0.0f); }

float CurveCar::GetDerivativeLength() const { return road_ != nullptr ? Length(road_->GetDerivative(t_)) : 0.0f; }

void CurveCar::Update(float deltaTime) {
	if (road_ == nullptr || deltaTime <= 0.0f) {
		return;
	}

	float parameterStep = 0.0f;
	if (settings_.mode == MovementMode::Duration) {
		if (settings_.duration <= 0.0f) {
			return;
		}
		parameterStep = deltaTime / settings_.duration;
	} else {
		const float derivativeLength = GetDerivativeLength();
		// 接線がゼロの地点では割り算も向きの計算もできないため停止する。
		if (derivativeLength < 1e-6f) {
			measuredSpeed_ = 0.0f;
			hasSpeedMeasurement_ = false;
			return;
		}
		// 目標の移動距離を、tを1増やすあたりの距離で割る。
		parameterStep = settings_.speed * deltaTime / derivativeLength;
	}
	t_ += parameterStep;
	if (t_ >= 1.0f) {
		t_ = 0.0f;
		position_ = road_->GetPosition(t_);
		prevPosition_ = position_;
		// 終点から始点への瞬間移動は走行速度の計測に含めない。
		measuredSpeed_ = 0.0f;
		hasSpeedMeasurement_ = false;
		return;
	}

	position_ = road_->GetPosition(t_);
	// 2台とも位置の差分から測ることで、同じ基準で速さを比較する。
	measuredSpeed_ = Length(Subtract(position_, prevPosition_)) / deltaTime;
	prevPosition_ = position_;
	hasSpeedMeasurement_ = true;
}

void CurveCar::Draw() const {
	if (road_ == nullptr) {
		return;
	}
	const Vector2 forward = Normalize(road_->GetDerivative(t_));
	const Vector2 side = {-forward.y, forward.x};
	const Vector2 tip = Add(position_, Multiply(settings_.frontLength, forward));
	const Vector2 back = Subtract(position_, Multiply(settings_.backLength, forward));
	const Vector2 right = Add(back, Multiply(settings_.halfWidth, side));
	const Vector2 left = Subtract(back, Multiply(settings_.halfWidth, side));
	Novice::DrawTriangle(static_cast<int>(tip.x), static_cast<int>(tip.y), static_cast<int>(right.x), static_cast<int>(right.y),
		static_cast<int>(left.x), static_cast<int>(left.y), settings_.color, kFillModeSolid);
}
