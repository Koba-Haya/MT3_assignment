#pragma once

struct Vector3 {
	float x; // X座標
	float y; // Y座標
	float z; // Z座標
	Vector3& operator*=(float s) {
		x *= s;
		y *= s;
		z *= s;
		return *this;
	}
	Vector3& operator-=(const Vector3& v) {
		x -= v.x;
		y -= v.y;
		z -= v.z;
		return *this;
	}
	Vector3& operator+=(const Vector3& v) {
		x += v.x;
		y += v.y;
		z += v.z;
		return *this;
	}
	Vector3& operator/=(float s) {
		x /= s;
		y /= s;
		z /= s;
		return *this;
	}
};

struct Matrix4x4 {
	float m[4][4]; // 4x4行列
};

struct Matrix3x3 {
	float m[3][3]; // 3x3行列
};

struct Matrix1x1 {
	float m[1][1]; // 1x1行列
};

struct Matrix1x3 {
	float m[1][3]; // 1x3行列
};

struct Matrix3x1 {
	float m[3][1]; // 3x1行列
};

struct Sphere {
	Vector3 center; // 中心点
	float radius;   // 半径
};

struct Plane {
	Vector3 normal; // 法線
	float distance; // 距離
};

struct Segment {
	Vector3 origin; // 原点
	Vector3 diff;   // 終点への差分ベクトル
};

struct Triangle {
	Vector3 vertices[3]; // 原点
};

struct AABB {
	Vector3 min; // 最小点
	Vector3 max; // 最大点
};

struct OBB {
	Vector3 center;          // 中心点
	Vector3 orientations[3]; // 座標軸。正規化・直行必要
	Vector3 size;            // 中心点から面までの距離
};

struct Spring {
	Vector3 anchor;           // アンカー。固定された端の位置
	float naturalLength;      // 自然長
	float stiffness;          // 剛性。バネ定数k
	float dampingCoefficient; // 減衰係数
};

struct Ball {
	Vector3 position;    // ボールの位置
	Vector3 velocity;    // ボールの速度
	Vector3 aceleration; // ボールの加速度
	float mass;          // ボールの質量
	float radius;        // ボールの半径
	unsigned int color;  // ボールの色
};

struct Quaternion {
	float x; // i成分
	float y; // j成分
	float z; // k成分
	float w; // スカラー成分
};