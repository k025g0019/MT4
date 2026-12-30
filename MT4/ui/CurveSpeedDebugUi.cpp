#include "CurveSpeedDebugUi.h"

#include "../object/CurveCar.h"

#include <Novice.h>

#ifdef USE_IMGUI
#include <imgui.h>
#endif // USE_IMGUI

void CurveSpeedDebugUi::Draw(const CurveCar& carA, CurveCar& carB) {
	// Release構成でも2台の対応と実測値が分かるよう画面にも表示する。
	if (carA.HasSpeedMeasurement()) {
		Novice::ScreenPrintf(20, 20, "Car A: RED / t += deltaTime / 3 / %.2f px/s", carA.GetMeasuredSpeed());
	} else {
		Novice::ScreenPrintf(20, 20, "Car A: RED / measured -- (start/reset)");
	}
	if (carB.HasSpeedMeasurement()) {
		Novice::ScreenPrintf(20, 40, "Car B: GREEN / target %.2f / measured %.2f px/s", carB.GetSpeed(), carB.GetMeasuredSpeed());
	} else {
		Novice::ScreenPrintf(20, 40, "Car B: GREEN / target %.2f / measured -- (start/reset)", carB.GetSpeed());
	}
	Novice::ScreenPrintf(20, 60, "Car B: |B'(t)| = %.2f / t = %.3f", carB.GetDerivativeLength(), carB.GetT());
	Novice::ScreenPrintf(20, 80, "Reset frame: measurement skipped. ESC: exit.");

#ifdef USE_IMGUI
	ImGui::SetNextWindowPos(ImVec2(20.0f, 110.0f), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(380.0f, 230.0f), ImGuiCond_FirstUseEver);
	ImGui::Begin("Curve Speed");
	float speed = carB.GetSpeed();
	// キーボードから数値を直接入力した場合も課題の範囲内に収める。
	if (ImGui::SliderFloat("Car B speed (px/s)", &speed, 100.0f, 800.0f, "%.1f")) {
		if (speed < 100.0f) {
			speed = 100.0f;
		}
		if (speed > 800.0f) {
			speed = 800.0f;
		}
		carB.SetSpeed(speed);
	}
	ImGui::Text("Car A (red): 3 seconds / t = %.3f", carA.GetT());
	if (carA.HasSpeedMeasurement()) {
		ImGui::Text("Measured A: %.2f px/s", carA.GetMeasuredSpeed());
	} else {
		ImGui::TextUnformatted("Measured A: -- (start/reset)");
	}
	ImGui::Separator();
	ImGui::Text("Car B (green): t = %.3f", carB.GetT());
	if (carB.HasSpeedMeasurement()) {
		ImGui::Text("Measured B: %.2f px/s", carB.GetMeasuredSpeed());
	} else {
		ImGui::TextUnformatted("Measured B: -- (start/reset)");
	}
	ImGui::Text("Car B |B'(t)|: %.2f", carB.GetDerivativeLength());
	ImGui::End();
#endif // USE_IMGUI
}
