#include <Novice.h>
#include <cstring>

#include "scene/GameScene.h"

namespace {
constexpr char kWindowTitle[] = "Keyframe Animation";
constexpr int kWindowWidth = 1280;
constexpr int kWindowHeight = 720;
} // namespace

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {
	Novice::Initialize(kWindowTitle, kWindowWidth, kWindowHeight);
	char keys[256] = {};
	char preKeys[256] = {};
	GameScene scene;
	scene.Initialize();

	while (Novice::ProcessMessage() == 0) {
		Novice::BeginFrame();
		std::memcpy(preKeys, keys, sizeof(keys));
		Novice::GetHitKeyStateAll(keys);

		// mainはアプリの進行を担当し、オブジェクトの処理はシーンへ任せる。
		scene.Update();
		scene.Draw();

		Novice::EndFrame();
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	Novice::Finalize();
	return 0;
}
