#include "GameScene.h"

#include "../ui/CurveSpeedDebugUi.h"

#include <Novice.h>

void GameScene::Initialize() {
	road_.Initialize(BezierRoad::Settings{});
	CurveCar::Settings settings;
	settings.mode = CurveCar::MovementMode::Duration;
	settings.duration = 3.0f;
	settings.color = RED;
	carA_.Initialize(road_, settings);
	settings.mode = CurveCar::MovementMode::ConstantSpeed;
	settings.speed = 350.0f;
	settings.color = GREEN;
	carB_.Initialize(road_, settings);
}

void GameScene::Update() {
	carA_.Update(kDeltaTime);
	carB_.Update(kDeltaTime);
}

void GameScene::Draw() {
	road_.Draw();
	carA_.Draw();
	carB_.Draw();
	CurveSpeedDebugUi::Draw(carA_, carB_);
}
