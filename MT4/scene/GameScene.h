#pragma once

#include "../object/AnimatedBox.h"

// 位置と回転を別チャンネルで補間するキーフレームアニメーションのシーン。
class GameScene {
public:
	void Initialize();
	void Update();
	void Draw();

private:
	static constexpr float kDeltaTime = 1.0f / 60.0f;
	AnimatedBox box_;
};
