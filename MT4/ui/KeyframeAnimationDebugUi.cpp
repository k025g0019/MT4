#include "KeyframeAnimationDebugUi.h"

#include "../component/KeyframeAnimationComponent.h"

#include <Novice.h>

#ifdef USE_IMGUI
#include <imgui.h>
#endif // USE_IMGUI

void KeyframeAnimationDebugUi::Draw(KeyframeAnimationComponent& animation) {
#ifdef USE_IMGUI
	ImGui::SetNextWindowPos(ImVec2(20.0f, 110.0f), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(440.0f, 220.0f), ImGuiCond_FirstUseEver);
	ImGui::Begin("Keyframe Animation");
	if (ImGui::Button(animation.IsPlaying() ? "Pause" : "Play")) {
		if (animation.IsPlaying()) {
			animation.Pause();
		} else {
			animation.Play();
		}
	}
	ImGui::SameLine();
	bool isLoop = animation.IsLoop();
	if (ImGui::Checkbox("Loop", &isLoop)) {
		animation.SetLoop(isLoop);
	}
	float time = animation.GetTime();
	// Ctrl+クリックの直接入力も有効。シーク結果をそのフレームで反映する。
	if (ImGui::SliderFloat("Time", &time, 0.0f, animation.GetDuration(), "%.3f s", ImGuiSliderFlags_AlwaysClamp)) {
		animation.SetTime(time);
	}
	const Vector3& translate = animation.GetTranslate();
	const Quaternion& rotate = animation.GetRotate();
	ImGui::Text("Translate: (%.2f, %.2f, %.2f)", translate.x, translate.y, translate.z);
	ImGui::Text("Rotate: (%.2f, %.2f, %.2f, %.2f)", rotate.x, rotate.y, rotate.z, rotate.w);
	ImGui::TextUnformatted("Pause, then Ctrl+click Time to enter 0.75.");
	ImGui::End();
#endif // USE_IMGUI

	const Vector3& position = animation.GetTranslate();
	const Quaternion& rotation = animation.GetRotate();
	Novice::ScreenPrintf(20, 20, "Time: %.3f / %.1f s / %s / Loop: %s", animation.GetTime(), animation.GetDuration(),
		animation.IsPlaying() ? "Playing" : "Paused", animation.IsLoop() ? "On" : "Off");
	Novice::ScreenPrintf(20, 40, "Translate: (%.2f, %.2f, %.2f)", position.x, position.y, position.z);
	Novice::ScreenPrintf(20, 60, "Rotate: (%.2f, %.2f, %.2f, %.2f)", rotation.x, rotation.y, rotation.z, rotation.w);
	Novice::ScreenPrintf(20, 80, "ESC: exit / Playback controls: ImGui (Debug or Develop)");
}
