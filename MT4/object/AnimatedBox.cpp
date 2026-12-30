#include "AnimatedBox.h"

#include <Novice.h>
#include <algorithm>
#include <cstddef>

void AnimatedBox::Initialize(const Settings& settings) {
	animation_.Initialize(settings.animation);
	boxSize_ = (std::max)(settings.boxSize, 0.0f);
	keyPointRadius_ = (std::max)(settings.keyPointRadius, 0);
	boxColor_ = settings.boxColor;
	pathColor_ = settings.pathColor;
	keyPointColor_ = settings.keyPointColor;
}

void AnimatedBox::Update(float deltaTime) { animation_.Update(deltaTime); }

void AnimatedBox::DrawPath() const {
	const auto& keys = animation_.GetTranslateKeys();
	for (std::size_t index = 0; index < keys.size(); ++index) {
		const Vector3& point = keys[index].value;
		if (index + 1 < keys.size()) {
			const Vector3& next = keys[index + 1].value;
			Novice::DrawLine(static_cast<int>(point.x), static_cast<int>(point.y), static_cast<int>(next.x), static_cast<int>(next.y), pathColor_);
		}
		Novice::DrawEllipse(static_cast<int>(point.x), static_cast<int>(point.y), keyPointRadius_, keyPointRadius_, 0.0f, keyPointColor_, kFillModeSolid);
		// 始点と終点が重なっても両方の時刻を読めるよう、ラベルを上下に分ける。
		const int labelOffsetY = index == keys.size() - 1 ? 14 : -28;
		Novice::ScreenPrintf(static_cast<int>(point.x) + 10, static_cast<int>(point.y) + labelOffsetY, "Key %d: %.1fs", static_cast<int>(index), keys[index].time);
	}
}

void AnimatedBox::Draw() const {
	DrawPath();
	const Vector3& translate = animation_.GetTranslate();
	// 課題では画面座標の位置を描画し、3D回転チャンネルはUIの値で確認する。
	Novice::DrawBox(static_cast<int>(translate.x - boxSize_ * 0.5f), static_cast<int>(translate.y - boxSize_ * 0.5f),
		static_cast<int>(boxSize_), static_cast<int>(boxSize_), 0.0f, boxColor_, kFillModeSolid);
}
