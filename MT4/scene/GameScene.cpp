#include "GameScene.h"

#include "../ui/KeyframeAnimationDebugUi.h"

#include <numbers>

void GameScene::Initialize() {
	AnimatedBox::Settings settings;
	settings.animation.duration = 3.0f;
	settings.animation.translateKeys = {
		{0.0f, {240.0f, 520.0f, 0.0f}},
		{1.0f, {640.0f, 160.0f, 0.0f}},
		{2.0f, {1040.0f, 520.0f, 0.0f}},
		{3.0f, {240.0f, 520.0f, 0.0f}},
	};
	// 軸の正規化はMakeRotateAxisAngleQuaternion内で行う。
	const Quaternion middleRotation = MakeRotateAxisAngleQuaternion(Vector3{0.3f, 1.0f, 0.2f}, std::numbers::pi_v<float> * 0.75f);
	settings.animation.rotateKeys = {
		{0.0f, IdentityQuaternion()},
		{1.5f, middleRotation},
		{3.0f, IdentityQuaternion()},
	};
	box_.Initialize(settings);
}

void GameScene::Update() {
	box_.Update(kDeltaTime);
}

void GameScene::Draw() {
	// UIでシークした値を、そのフレームの四角形の描画にも使う。
	KeyframeAnimationDebugUi::Draw(box_.GetAnimation());
	box_.Draw();
}
