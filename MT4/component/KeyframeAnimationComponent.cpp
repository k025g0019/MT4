#include "KeyframeAnimationComponent.h"

#include <algorithm>
#include <cmath>

void KeyframeAnimationComponent::Initialize(const Settings& settings) {
	settings_ = settings;
	settings_.duration = (std::max)(settings_.duration, 0.0f);
	// キーの並び替えは初期化時だけ行い、毎フレームの処理を軽くする。
	const auto earlier = [](const auto& lhs, const auto& rhs) { return lhs.time < rhs.time; };
	std::stable_sort(settings_.translateKeys.begin(), settings_.translateKeys.end(), earlier);
	std::stable_sort(settings_.rotateKeys.begin(), settings_.rotateKeys.end(), earlier);
	currentTime_ = 0.0f;
	if (settings_.duration <= 0.0f) {
		settings_.isPlaying = false;
	}
	Evaluate();
}

void KeyframeAnimationComponent::Update(float deltaTime) {
	if (!settings_.isPlaying || settings_.duration <= 0.0f || deltaTime <= 0.0f) {
		return;
	}
	currentTime_ += deltaTime;
	if (currentTime_ >= settings_.duration) {
		if (settings_.isLoop) {
			// 小数の余りを使い、末尾を超えた分も次の周回へ引き継ぐ。
			currentTime_ = std::fmod(currentTime_, settings_.duration);
		} else {
			currentTime_ = settings_.duration;
			settings_.isPlaying = false;
		}
	}
	Evaluate();
}

void KeyframeAnimationComponent::Play() {
	if (settings_.duration <= 0.0f) {
		return;
	}
	// 途中のPauseからは続行し、末尾で止まっていた場合は先頭から再開する。
	if (currentTime_ >= settings_.duration) {
		SetTime(0.0f);
	}
	settings_.isPlaying = true;
}

void KeyframeAnimationComponent::Pause() { settings_.isPlaying = false; }

void KeyframeAnimationComponent::SetTime(float time) {
	currentTime_ = std::clamp(time, 0.0f, settings_.duration);
	// 停止中もシークした瞬間に位置と回転を更新する。
	Evaluate();
}

void KeyframeAnimationComponent::Evaluate() {
	translate_ = CalculateValue(settings_.translateKeys, currentTime_);
	rotate_ = CalculateValue(settings_.rotateKeys, currentTime_);
}
