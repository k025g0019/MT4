#pragma once

#include "../Quaternion.h"
#include "../math/Vector3.h"

#include <vector>

// 位置と回転は、異なる時刻・個数のキーを持つ独立したチャンネル。
struct KeyframeVector3 {
	float time;
	Vector3 value;
};

struct KeyframeQuaternion {
	float time;
	Quaternion value;
};

// キーは時刻の昇順に並べる。範囲外は先頭または末尾の値を返す。
// 空のチャンネルは、位置なら原点、回転なら無回転として扱う。
// ループの折り返しは、再生を管理する側で行う。
Vector3 CalculateValue(const std::vector<KeyframeVector3>& keyframes, float time);
Quaternion CalculateValue(const std::vector<KeyframeQuaternion>& keyframes, float time);
