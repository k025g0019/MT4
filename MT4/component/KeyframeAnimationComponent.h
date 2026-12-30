#pragma once

#include "../animation/Keyframe.h"

// チャンネルの補間と再生状態を管理する。描画先の形状には依存しない。
class KeyframeAnimationComponent {
public:
	struct Settings {
		std::vector<KeyframeVector3> translateKeys;
		std::vector<KeyframeQuaternion> rotateKeys;
		float duration = 3.0f;
		bool isLoop = true;
		bool isPlaying = true;
	};

	void Initialize(const Settings& settings);
	void Update(float deltaTime);
	void Play();
	void Pause();
	void SetTime(float time);
	void SetLoop(bool isLoop) { settings_.isLoop = isLoop; }

	float GetTime() const { return currentTime_; }
	float GetDuration() const { return settings_.duration; }
	bool IsPlaying() const { return settings_.isPlaying; }
	bool IsLoop() const { return settings_.isLoop; }
	const Vector3& GetTranslate() const { return translate_; }
	const Quaternion& GetRotate() const { return rotate_; }
	const std::vector<KeyframeVector3>& GetTranslateKeys() const { return settings_.translateKeys; }

private:
	void Evaluate();

	Settings settings_;
	float currentTime_ = 0.0f;
	Vector3 translate_ = {};
	Quaternion rotate_ = {0.0f, 0.0f, 0.0f, 1.0f};
};
