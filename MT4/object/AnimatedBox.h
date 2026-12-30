#pragma once

#include "../component/KeyframeAnimationComponent.h"

// アニメーションの結果を使い、画面上の四角形と位置キーの軌道を描く。
class AnimatedBox {
public:
	struct Settings {
		KeyframeAnimationComponent::Settings animation;
		float boxSize = 48.0f;
		int keyPointRadius = 6;
		unsigned int boxColor = 0x4FC3F7FF;
		unsigned int pathColor = 0xFFFFFFFF;
		unsigned int keyPointColor = 0xFFAB40FF;
	};

	void Initialize(const Settings& settings);
	void Update(float deltaTime);
	void Draw() const;
	KeyframeAnimationComponent& GetAnimation() { return animation_; }

private:
	void DrawPath() const;

	KeyframeAnimationComponent animation_;
	float boxSize_ = 48.0f;
	int keyPointRadius_ = 6;
	unsigned int boxColor_ = 0x4FC3F7FF;
	unsigned int pathColor_ = 0xFFFFFFFF;
	unsigned int keyPointColor_ = 0xFFAB40FF;
};
