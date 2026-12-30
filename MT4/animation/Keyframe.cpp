#include "Keyframe.h"

#include "../math/Interpolation.h"

#include <cstddef>

namespace {
// 区間の探索と割合の計算は共通にし、値の型に合う補間だけを渡す。
template <typename Keyframe, typename Value, typename Interpolate>
Value CalculateChannelValue(const std::vector<Keyframe>& keyframes, float time, const Value& defaultValue, Interpolate interpolate) {
	if (keyframes.empty()) {
		return defaultValue;
	}
	if (keyframes.size() == 1 || time <= keyframes.front().time) {
		return keyframes.front().value;
	}
	for (std::size_t index = 0; index + 1 < keyframes.size(); ++index) {
		const Keyframe& current = keyframes[index];
		const Keyframe& next = keyframes[index + 1];
		if (current.time <= time && time < next.time) {
			// 同時刻のキー同士はこの条件に入らないため、ゼロ除算を避けられる。
			const float segmentLength = next.time - current.time;
			const float u = (time - current.time) / segmentLength;
			return interpolate(current.value, next.value, u);
		}
	}
	return keyframes.back().value;
}
} // namespace

Vector3 CalculateValue(const std::vector<KeyframeVector3>& keyframes, float time) {
	return CalculateChannelValue(keyframes, time, Vector3{}, [](const Vector3& from, const Vector3& to, float u) {
		return Lerp(from, to, u);
	});
}

Quaternion CalculateValue(const std::vector<KeyframeQuaternion>& keyframes, float time) {
	return CalculateChannelValue(keyframes, time, IdentityQuaternion(), [](const Quaternion& from, const Quaternion& to, float u) {
		return Slerp(from, to, u);
	});
}
