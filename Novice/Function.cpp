#include "Function.h"

static const int kRowHeight = 20;
static const int kColumnWidth = 60;

Vector3 Add(const Vector3& v1, const Vector3& v2) {
	Vector3 result;
	result.x = v1.x + v2.x;
	result.y = v1.y + v2.y;
	result.z = v1.z + v2.z;
	return result;
}

Vector3 Subtract(const Vector3& v1, const Vector3& v2) {
	Vector3 result;
	result.x = v1.x - v2.x;
	result.y = v1.y - v2.y;
	result.z = v1.z - v2.z;
	return result;
}

Vector3 Multiply(float& s, const Vector3& v) {
	Vector3 result = {v.x * s, v.y * s, v.z * s};
	return result;
}

Matrix4x4 MakePerspectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip) {
	Matrix4x4 result;
	result = {(1.0f / aspectRatio) * (1.0f / std::tanf(fovY / 2.0f)), 0, 0, 0, 0, (1.0f / std::tanf(fovY / 2.0f)), 0, 0, 0, 0, farClip / (farClip - nearClip), 1, 0, 0,
	          (-nearClip * farClip) / (farClip - nearClip),           0};
	return result;
}

Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height, float minDepth, float maxDepth) {
	Matrix4x4 result;
	result = {width / 2.0f, 0, 0, 0, 0, -height / 2.0f, 0, 0, 0, 0, maxDepth - minDepth, 0, left + (width / 2.0f), top + (height / 2.0f), minDepth, 1};
	return result;
}

Matrix4x4 MakeRotateXMatrix(float radian) {
	Matrix4x4 result;
	result = {1, 0, 0, 0, 0, std::cosf(radian), std::sinf(radian), 0, 0, -std::sinf(radian), std::cosf(radian), 0, 0, 0, 0, 1};

	return result;
}

Matrix4x4 MakeRotateYMatrix(float radian) {
	Matrix4x4 result;
	result = {std::cosf(radian), 0, -std::sinf(radian), 0, 0, 1, 0, 0, std::sinf(radian), 0, std::cosf(radian), 0, 0, 0, 0, 1};

	return result;
}

Matrix4x4 MakeRotateZMatrix(float radian) {
	Matrix4x4 result;
	result = {std::cosf(radian), std::sinf(radian), 0, 0, -std::sinf(radian), std::cosf(radian), 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};

	return result;
}

Vector3 Transform(const Vector3& vector, const Matrix4x4& matrix) {
	Vector3 result;
	result.x = vector.x * matrix.m[0][0] + vector.y * matrix.m[1][0] + vector.z * matrix.m[2][0] + 1.0f * matrix.m[3][0];
	result.y = vector.x * matrix.m[0][1] + vector.y * matrix.m[1][1] + vector.z * matrix.m[2][1] + 1.0f * matrix.m[3][1];
	result.z = vector.x * matrix.m[0][2] + vector.y * matrix.m[1][2] + vector.z * matrix.m[2][2] + 1.0f * matrix.m[3][2];
	float w = vector.x * matrix.m[0][3] + vector.y * matrix.m[1][3] + vector.z * matrix.m[2][3] + 1.0f * matrix.m[3][3];
	assert(w != 0.0f);
	result.x /= w;
	result.y /= w;
	result.z /= w;
	return result;
}

Matrix4x4 Inverse(const Matrix4x4& m) {
	float determinant;
	determinant =
	    m.m[0][0] * m.m[1][1] * m.m[2][2] * m.m[3][3] + m.m[0][0] * m.m[1][2] * m.m[2][3] * m.m[3][1] + m.m[0][0] * m.m[1][3] * m.m[2][1] * m.m[3][2] - m.m[0][0] * m.m[1][3] * m.m[2][2] * m.m[3][1] -
	    m.m[0][0] * m.m[1][2] * m.m[2][1] * m.m[3][3] - m.m[0][0] * m.m[1][1] * m.m[2][3] * m.m[3][2] - m.m[0][1] * m.m[1][0] * m.m[2][2] * m.m[3][3] - m.m[0][2] * m.m[1][0] * m.m[2][3] * m.m[3][1] -
	    m.m[0][3] * m.m[1][0] * m.m[2][1] * m.m[3][2] + m.m[0][3] * m.m[1][0] * m.m[2][2] * m.m[3][1] + m.m[0][2] * m.m[1][0] * m.m[2][1] * m.m[3][3] + m.m[0][1] * m.m[1][0] * m.m[2][3] * m.m[3][2] +
	    m.m[0][1] * m.m[1][2] * m.m[2][0] * m.m[3][3] + m.m[0][2] * m.m[1][3] * m.m[2][0] * m.m[3][1] + m.m[0][3] * m.m[1][1] * m.m[2][0] * m.m[3][2] - m.m[0][3] * m.m[1][2] * m.m[2][0] * m.m[3][1] -
	    m.m[0][2] * m.m[1][1] * m.m[2][0] * m.m[3][3] - m.m[0][1] * m.m[1][3] * m.m[2][0] * m.m[3][2] - m.m[0][1] * m.m[1][2] * m.m[2][3] * m.m[3][0] - m.m[0][2] * m.m[1][3] * m.m[2][1] * m.m[3][0] -
	    m.m[0][3] * m.m[1][1] * m.m[2][2] * m.m[3][0] + m.m[0][3] * m.m[1][2] * m.m[2][1] * m.m[3][0] + m.m[0][2] * m.m[1][1] * m.m[2][3] * m.m[3][0] + m.m[0][1] * m.m[1][3] * m.m[2][2] * m.m[3][0];
	Matrix4x4 result;
	result = {
	    (m.m[1][1] * m.m[2][2] * m.m[3][3] + m.m[1][2] * m.m[2][3] * m.m[3][1] + m.m[1][3] * m.m[2][1] * m.m[3][2] - m.m[1][3] * m.m[2][2] * m.m[3][1] - m.m[1][2] * m.m[2][1] * m.m[3][3] -
	     m.m[1][1] * m.m[2][3] * m.m[3][2]) /
	        determinant,
	    (-m.m[0][1] * m.m[2][2] * m.m[3][3] - m.m[0][2] * m.m[2][3] * m.m[3][1] - m.m[0][3] * m.m[2][1] * m.m[3][2] + m.m[0][3] * m.m[2][2] * m.m[3][1] + m.m[0][2] * m.m[2][1] * m.m[3][3] +
	     m.m[0][1] * m.m[2][3] * m.m[3][2]) /
	        determinant,
	    (m.m[0][1] * m.m[1][2] * m.m[3][3] + m.m[0][2] * m.m[1][3] * m.m[3][1] + m.m[0][3] * m.m[1][1] * m.m[3][2] - m.m[0][3] * m.m[1][2] * m.m[3][1] - m.m[0][2] * m.m[1][1] * m.m[3][3] -
	     m.m[0][1] * m.m[1][3] * m.m[3][2]) /
	        determinant,
	    (-m.m[0][1] * m.m[1][2] * m.m[2][3] - m.m[0][2] * m.m[1][3] * m.m[2][1] - m.m[0][3] * m.m[1][1] * m.m[2][2] + m.m[0][3] * m.m[1][2] * m.m[2][1] + m.m[0][2] * m.m[1][1] * m.m[2][3] +
	     m.m[0][1] * m.m[1][3] * m.m[2][2]) /
	        determinant,
	    (-m.m[1][0] * m.m[2][2] * m.m[3][3] - m.m[1][2] * m.m[2][3] * m.m[3][0] - m.m[1][3] * m.m[2][0] * m.m[3][2] + m.m[1][3] * m.m[2][2] * m.m[3][0] + m.m[1][2] * m.m[2][0] * m.m[3][3] +
	     m.m[1][0] * m.m[2][3] * m.m[3][2]) /
	        determinant,
	    (m.m[0][0] * m.m[2][2] * m.m[3][3] + m.m[0][2] * m.m[2][3] * m.m[3][0] + m.m[0][3] * m.m[2][0] * m.m[3][2] - m.m[0][3] * m.m[2][2] * m.m[3][0] - m.m[0][2] * m.m[2][0] * m.m[3][3] -
	     m.m[0][0] * m.m[2][3] * m.m[3][2]) /
	        determinant,
	    (-m.m[0][0] * m.m[1][2] * m.m[3][3] - m.m[0][2] * m.m[1][3] * m.m[3][0] - m.m[0][3] * m.m[1][0] * m.m[3][2] + m.m[0][3] * m.m[1][2] * m.m[3][0] + m.m[0][2] * m.m[1][0] * m.m[3][3] +
	     m.m[0][0] * m.m[1][3] * m.m[3][2]) /
	        determinant,
	    (m.m[0][0] * m.m[1][2] * m.m[2][3] + m.m[0][2] * m.m[1][3] * m.m[2][0] + m.m[0][3] * m.m[1][0] * m.m[2][2] - m.m[0][3] * m.m[1][2] * m.m[2][0] - m.m[0][2] * m.m[1][0] * m.m[2][3] -
	     m.m[0][0] * m.m[1][3] * m.m[2][2]) /
	        determinant,
	    (m.m[1][0] * m.m[2][1] * m.m[3][3] + m.m[1][1] * m.m[2][3] * m.m[3][0] + m.m[1][3] * m.m[2][0] * m.m[3][1] - m.m[1][3] * m.m[2][1] * m.m[3][0] - m.m[1][1] * m.m[2][0] * m.m[3][3] -
	     m.m[1][0] * m.m[2][3] * m.m[3][1]) /
	        determinant,
	    (-m.m[0][0] * m.m[2][1] * m.m[3][3] - m.m[0][1] * m.m[2][3] * m.m[3][0] - m.m[0][3] * m.m[2][0] * m.m[3][1] + m.m[0][3] * m.m[2][1] * m.m[3][0] + m.m[0][1] * m.m[2][0] * m.m[3][3] +
	     m.m[0][0] * m.m[2][3] * m.m[3][1]) /
	        determinant,
	    (m.m[0][0] * m.m[1][1] * m.m[3][3] + m.m[0][1] * m.m[1][3] * m.m[3][0] + m.m[0][3] * m.m[1][0] * m.m[3][1] - m.m[0][3] * m.m[1][1] * m.m[3][0] - m.m[0][1] * m.m[1][0] * m.m[3][3] -
	     m.m[0][0] * m.m[1][3] * m.m[3][1]) /
	        determinant,
	    (-m.m[0][0] * m.m[1][1] * m.m[2][3] - m.m[0][1] * m.m[1][3] * m.m[2][0] - m.m[0][3] * m.m[1][0] * m.m[2][1] + m.m[0][3] * m.m[1][1] * m.m[2][0] + m.m[0][1] * m.m[1][0] * m.m[2][3] +
	     m.m[0][0] * m.m[1][3] * m.m[2][1]) /
	        determinant,
	    (-m.m[1][0] * m.m[2][1] * m.m[3][2] - m.m[1][1] * m.m[2][2] * m.m[3][0] - m.m[1][2] * m.m[2][0] * m.m[3][1] + m.m[1][2] * m.m[2][1] * m.m[3][0] + m.m[1][1] * m.m[2][0] * m.m[3][2] +
	     m.m[1][0] * m.m[2][2] * m.m[3][1]) /
	        determinant,
	    (m.m[0][0] * m.m[2][1] * m.m[3][2] + m.m[0][1] * m.m[2][2] * m.m[3][0] + m.m[0][2] * m.m[2][0] * m.m[3][1] - m.m[0][2] * m.m[2][1] * m.m[3][0] - m.m[0][1] * m.m[2][0] * m.m[3][2] -
	     m.m[0][0] * m.m[2][2] * m.m[3][1]) /
	        determinant,
	    (-m.m[0][0] * m.m[1][1] * m.m[3][2] - m.m[0][1] * m.m[1][2] * m.m[3][0] - m.m[0][2] * m.m[1][0] * m.m[3][1] + m.m[0][2] * m.m[1][1] * m.m[3][0] + m.m[0][1] * m.m[1][0] * m.m[3][2] +
	     m.m[0][0] * m.m[1][2] * m.m[3][1]) /
	        determinant,
	    (m.m[0][0] * m.m[1][1] * m.m[2][2] + m.m[0][1] * m.m[1][2] * m.m[2][0] + m.m[0][2] * m.m[1][0] * m.m[2][1] - m.m[0][2] * m.m[1][1] * m.m[2][0] - m.m[0][1] * m.m[1][0] * m.m[2][2] -
	     m.m[0][0] * m.m[1][2] * m.m[2][1]) /
	        determinant};
	return result;
}

Matrix4x4 MatrixAdd(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result;
	result.m[0][0] = m1.m[0][0] + m2.m[0][0];
	result.m[0][1] = m1.m[0][1] + m2.m[0][1];
	result.m[0][2] = m1.m[0][2] + m2.m[0][2];
	result.m[0][3] = m1.m[0][3] + m2.m[0][3];
	result.m[1][0] = m1.m[0][0] + m2.m[0][0];
	result.m[1][1] = m1.m[0][1] + m2.m[0][1];
	result.m[1][2] = m1.m[0][2] + m2.m[0][2];
	result.m[1][3] = m1.m[0][3] + m2.m[0][3];
	result.m[2][0] = m1.m[0][0] + m2.m[0][0];
	result.m[2][1] = m1.m[0][1] + m2.m[0][1];
	result.m[2][2] = m1.m[0][2] + m2.m[0][2];
	result.m[2][3] = m1.m[0][3] + m2.m[0][3];
	result.m[3][0] = m1.m[0][0] + m2.m[0][0];
	result.m[3][1] = m1.m[0][1] + m2.m[0][1];
	result.m[3][2] = m1.m[0][2] + m2.m[0][2];
	result.m[3][3] = m1.m[0][3] + m2.m[0][3];
	return result;
}

Matrix4x4 MatrixSubtract(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result;
	result.m[0][0] = m1.m[0][0] - m2.m[0][0];
	result.m[0][1] = m1.m[0][1] - m2.m[0][1];
	result.m[0][2] = m1.m[0][2] - m2.m[0][2];
	result.m[0][3] = m1.m[0][3] - m2.m[0][3];
	result.m[1][0] = m1.m[0][0] - m2.m[0][0];
	result.m[1][1] = m1.m[0][1] - m2.m[0][1];
	result.m[1][2] = m1.m[0][2] - m2.m[0][2];
	result.m[1][3] = m1.m[0][3] - m2.m[0][3];
	result.m[2][0] = m1.m[0][0] - m2.m[0][0];
	result.m[2][1] = m1.m[0][1] - m2.m[0][1];
	result.m[2][2] = m1.m[0][2] - m2.m[0][2];
	result.m[2][3] = m1.m[0][3] - m2.m[0][3];
	result.m[3][0] = m1.m[0][0] - m2.m[0][0];
	result.m[3][1] = m1.m[0][1] - m2.m[0][1];
	result.m[3][2] = m1.m[0][2] - m2.m[0][2];
	result.m[3][3] = m1.m[0][3] - m2.m[0][3];
	return result;
}

Matrix4x4 MatrixMultiply(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result;
	result.m[0][0] = m1.m[0][0] * m2.m[0][0] + m1.m[0][1] * m2.m[1][0] + m1.m[0][2] * m2.m[2][0] + m1.m[0][3] * m2.m[3][0];
	result.m[0][1] = m1.m[0][0] * m2.m[0][1] + m1.m[0][1] * m2.m[1][1] + m1.m[0][2] * m2.m[2][1] + m1.m[0][3] * m2.m[3][1];
	result.m[0][2] = m1.m[0][0] * m2.m[0][2] + m1.m[0][1] * m2.m[1][2] + m1.m[0][2] * m2.m[2][2] + m1.m[0][3] * m2.m[3][2];
	result.m[0][3] = m1.m[0][0] * m2.m[0][3] + m1.m[0][1] * m2.m[1][3] + m1.m[0][2] * m2.m[2][3] + m1.m[0][3] * m2.m[3][3];
	result.m[1][0] = m1.m[1][0] * m2.m[0][0] + m1.m[1][1] * m2.m[1][0] + m1.m[1][2] * m2.m[2][0] + m1.m[1][3] * m2.m[3][0];
	result.m[1][1] = m1.m[1][0] * m2.m[0][1] + m1.m[1][1] * m2.m[1][1] + m1.m[1][2] * m2.m[2][1] + m1.m[1][3] * m2.m[3][1];
	result.m[1][2] = m1.m[1][0] * m2.m[0][2] + m1.m[1][1] * m2.m[1][2] + m1.m[1][2] * m2.m[2][2] + m1.m[1][3] * m2.m[3][2];
	result.m[1][3] = m1.m[1][0] * m2.m[0][3] + m1.m[1][1] * m2.m[1][3] + m1.m[1][2] * m2.m[2][3] + m1.m[1][3] * m2.m[3][3];
	result.m[2][0] = m1.m[2][0] * m2.m[0][0] + m1.m[2][1] * m2.m[1][0] + m1.m[2][2] * m2.m[2][0] + m1.m[2][3] * m2.m[3][0];
	result.m[2][1] = m1.m[2][0] * m2.m[0][1] + m1.m[2][1] * m2.m[1][1] + m1.m[2][2] * m2.m[2][1] + m1.m[2][3] * m2.m[3][1];
	result.m[2][2] = m1.m[2][0] * m2.m[0][2] + m1.m[2][1] * m2.m[1][2] + m1.m[2][2] * m2.m[2][2] + m1.m[2][3] * m2.m[3][2];
	result.m[2][3] = m1.m[2][0] * m2.m[0][3] + m1.m[2][1] * m2.m[1][3] + m1.m[2][2] * m2.m[2][3] + m1.m[2][3] * m2.m[3][3];
	result.m[3][0] = m1.m[3][0] * m2.m[0][0] + m1.m[3][1] * m2.m[1][0] + m1.m[3][2] * m2.m[2][0] + m1.m[3][3] * m2.m[3][0];
	result.m[3][1] = m1.m[3][0] * m2.m[0][1] + m1.m[3][1] * m2.m[1][1] + m1.m[3][2] * m2.m[2][1] + m1.m[3][3] * m2.m[3][1];
	result.m[3][2] = m1.m[3][0] * m2.m[0][2] + m1.m[3][1] * m2.m[1][2] + m1.m[3][2] * m2.m[2][2] + m1.m[3][3] * m2.m[3][2];
	result.m[3][3] = m1.m[3][0] * m2.m[0][3] + m1.m[3][1] * m2.m[1][3] + m1.m[3][2] * m2.m[2][3] + m1.m[3][3] * m2.m[3][3];
	return result;
}

Matrix4x4 MakeAffineMatrix(Vector3 scale, Vector3 rotate, Vector3 translate) {
	//====================
	// 拡縮の行列の作成
	//====================
	Matrix4x4 scaleMatrix4x4;
	scaleMatrix4x4.m[0][0] = scale.x;
	scaleMatrix4x4.m[0][1] = 0.0f;
	scaleMatrix4x4.m[0][2] = 0.0f;
	scaleMatrix4x4.m[0][3] = 0.0f;

	scaleMatrix4x4.m[1][0] = 0.0f;
	scaleMatrix4x4.m[1][1] = scale.y;
	scaleMatrix4x4.m[1][2] = 0.0f;
	scaleMatrix4x4.m[1][3] = 0.0f;

	scaleMatrix4x4.m[2][0] = 0.0f;
	scaleMatrix4x4.m[2][1] = 0.0f;
	scaleMatrix4x4.m[2][2] = scale.z;
	scaleMatrix4x4.m[2][3] = 0.0f;

	scaleMatrix4x4.m[3][0] = 0.0f;
	scaleMatrix4x4.m[3][1] = 0.0f;
	scaleMatrix4x4.m[3][2] = 0.0f;
	scaleMatrix4x4.m[3][3] = 1.0f;

	//===================
	// 回転の行列の作成
	//===================
	// Xの回転行列
	Matrix4x4 rotateMatrixX;
	rotateMatrixX.m[0][0] = 1.0f;
	rotateMatrixX.m[0][1] = 0.0f;
	rotateMatrixX.m[0][2] = 0.0f;
	rotateMatrixX.m[0][3] = 0.0f;

	rotateMatrixX.m[1][0] = 0.0f;
	rotateMatrixX.m[1][1] = cosf(rotate.x);
	rotateMatrixX.m[1][2] = sinf(rotate.x);
	rotateMatrixX.m[1][3] = 0.0f;

	rotateMatrixX.m[2][0] = 0.0f;
	rotateMatrixX.m[2][1] = -sinf(rotate.x);
	rotateMatrixX.m[2][2] = cosf(rotate.x);
	rotateMatrixX.m[2][3] = 0.0f;

	rotateMatrixX.m[3][0] = 0.0f;
	rotateMatrixX.m[3][1] = 0.0f;
	rotateMatrixX.m[3][2] = 0.0f;
	rotateMatrixX.m[3][3] = 1.0f;

	// Yの回転行列
	Matrix4x4 rotateMatrixY;
	rotateMatrixY.m[0][0] = cosf(rotate.y);
	rotateMatrixY.m[0][1] = 0.0f;
	rotateMatrixY.m[0][2] = -sinf(rotate.y);
	rotateMatrixY.m[0][3] = 0.0f;

	rotateMatrixY.m[1][0] = 0.0f;
	rotateMatrixY.m[1][1] = 1.0f;
	rotateMatrixY.m[1][2] = 0.0f;
	rotateMatrixY.m[1][3] = 0.0f;

	rotateMatrixY.m[2][0] = sinf(rotate.y);
	rotateMatrixY.m[2][1] = 0.0f;
	rotateMatrixY.m[2][2] = cosf(rotate.y);
	rotateMatrixY.m[2][3] = 0.0f;

	rotateMatrixY.m[3][0] = 0.0f;
	rotateMatrixY.m[3][1] = 0.0f;
	rotateMatrixY.m[3][2] = 0.0f;
	rotateMatrixY.m[3][3] = 1.0f;

	// Zの回転行列
	Matrix4x4 rotateMatrixZ;
	rotateMatrixZ.m[0][0] = cosf(rotate.z);
	rotateMatrixZ.m[0][1] = sinf(rotate.z);
	rotateMatrixZ.m[0][2] = 0.0f;
	rotateMatrixZ.m[0][3] = 0.0f;

	rotateMatrixZ.m[1][0] = -sinf(rotate.z);
	rotateMatrixZ.m[1][1] = cosf(rotate.z);
	rotateMatrixZ.m[1][2] = 0.0f;
	rotateMatrixZ.m[1][3] = 0.0f;

	rotateMatrixZ.m[2][0] = 0.0f;
	rotateMatrixZ.m[2][1] = 0.0f;
	rotateMatrixZ.m[2][2] = 1.0f;
	rotateMatrixZ.m[2][3] = 0.0f;

	rotateMatrixZ.m[3][0] = 0.0f;
	rotateMatrixZ.m[3][1] = 0.0f;
	rotateMatrixZ.m[3][2] = 0.0f;
	rotateMatrixZ.m[3][3] = 1.0f;

	// 回転行列の作成
	Matrix4x4 rotateMatrix4x4;

	rotateMatrix4x4 = MatrixMultiply(rotateMatrixX, MatrixMultiply(rotateMatrixY, rotateMatrixZ));

	//==================
	// 移動の行列の作成
	//==================
	Matrix4x4 translateMatrix4x4;
	translateMatrix4x4.m[0][0] = 1.0f;
	translateMatrix4x4.m[0][1] = 0.0f;
	translateMatrix4x4.m[0][2] = 0.0f;
	translateMatrix4x4.m[0][3] = 0.0f;

	translateMatrix4x4.m[1][0] = 0.0f;
	translateMatrix4x4.m[1][1] = 1.0f;
	translateMatrix4x4.m[1][2] = 0.0f;
	translateMatrix4x4.m[1][3] = 0.0f;

	translateMatrix4x4.m[2][0] = 0.0f;
	translateMatrix4x4.m[2][1] = 0.0f;
	translateMatrix4x4.m[2][2] = 1.0f;
	translateMatrix4x4.m[2][3] = 0.0f;

	translateMatrix4x4.m[3][0] = translate.x;
	translateMatrix4x4.m[3][1] = translate.y;
	translateMatrix4x4.m[3][2] = translate.z;
	translateMatrix4x4.m[3][3] = 1.0f;

	//====================
	// アフィン行列の作成
	//====================
	// 上で作った行列からアフィン行列を作る
	// アフィン行列の作成（スケール→回転→移動の順）
	Matrix4x4 affineMatrix4x4;
	affineMatrix4x4 = MatrixMultiply(scaleMatrix4x4, MatrixMultiply(rotateMatrix4x4, translateMatrix4x4));

	return affineMatrix4x4;
}

void DrawGrid(const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix) {
	const float kGridHalfWidth = 2.0f;
	const uint32_t kSubdivision = 10;
	const float kGridEvery = (kGridHalfWidth * 2.0f) / static_cast<float>(kSubdivision);

	for (uint32_t i = 0; i <= kSubdivision; ++i) {
		float offset = -kGridHalfWidth + i * kGridEvery;

		// 色を決定（中央線だけ黒、それ以外は灰色）
		uint32_t color = (offset == 0.0f) ? 0x000000FF : 0xAAAAAAFF;

		// Z方向（X軸に平行）
		Vector3 start = {-kGridHalfWidth, 0.0f, offset};
		Vector3 end = {kGridHalfWidth, 0.0f, offset};
		start = Transform(Transform(start, viewProjectionMatrix), viewportMatrix);
		end = Transform(Transform(end, viewProjectionMatrix), viewportMatrix);
		Novice::DrawLine(static_cast<int>(start.x), static_cast<int>(start.y), static_cast<int>(end.x), static_cast<int>(end.y), color);

		// X方向（Z軸に平行）
		start = {offset, 0.0f, -kGridHalfWidth};
		end = {offset, 0.0f, kGridHalfWidth};
		start = Transform(Transform(start, viewProjectionMatrix), viewportMatrix);
		end = Transform(Transform(end, viewProjectionMatrix), viewportMatrix);
		Novice::DrawLine(static_cast<int>(start.x), static_cast<int>(start.y), static_cast<int>(end.x), static_cast<int>(end.y), color);
	}
}

void DrawSegment(const Vector3& origin, const Vector3& diff, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	Vector3 start = Transform(Transform(origin, viewProjectionMatrix), viewportMatrix);
	Vector3 end = Transform(Transform(Add(origin, diff), viewProjectionMatrix), viewportMatrix);

	Novice::DrawLine(static_cast<int>(start.x), static_cast<int>(start.y), static_cast<int>(end.x), static_cast<int>(end.y), color);
}

float Length(const Vector3& v) {
	float result;
	result = {sqrtf(powf(v.x, 2) + powf(v.y, 2) + powf(v.z, 2))};
	return result;
}

float Dot(const Vector3& v1, const Vector3& v2) {
	float result;
	result = (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);
	return result;
}

bool IsCollision(const AABB& aabb, const Segment& segment) {
	float tMin = 0.0f;
	float tMax = 1.0f;

	Vector3 p = segment.origin;
	Vector3 d = segment.diff;

	for (int i = 0; i < 3; ++i) {
		float start = (&p.x)[i];
		float direction = (&d.x)[i];
		float minVal = (&aabb.min.x)[i];
		float maxVal = (&aabb.max.x)[i];

		if (fabsf(direction) < 1e-6f) {
			// 平行な場合：内側にあるか
			if (start < minVal || start > maxVal) {
				return false;
			}
		} else {
			float t1 = (minVal - start) / direction;
			float t2 = (maxVal - start) / direction;
			if (t1 > t2)
				std::swap(t1, t2);
			tMin = (std::max)(tMin, t1);
			tMax = (std::min)(tMax, t2);
			if (tMin > tMax)
				return false;
		}
	}
	return true;
}

bool IsCollisionOBBLine(const OBB& obb, const Matrix4x4& obbWorldMatrix, const Segment& worldsegment) {
	Matrix4x4 obbInverse = Inverse(obbWorldMatrix);

	Vector3 localOrigin = Transform(worldsegment.origin, obbInverse);
	Vector3 localEnd = Transform(Add(worldsegment.origin, worldsegment.diff), obbInverse);

	Segment localLine;
	localLine.origin = localOrigin;
	localLine.diff = Subtract(localEnd, localOrigin);

	AABB localAABB = {
	    {-obb.size.x, -obb.size.y, -obb.size.z},
        {+obb.size.x, +obb.size.y, +obb.size.z}
    };

	return IsCollision(localAABB, localLine);
}

Vector3 Perpendicular(const Vector3& vector) {
	if (vector.x != 0.0f || vector.y != 0.0f) {
		return {-vector.y, vector.x, 0.0f};
	}
	return {0.0f, -vector.z, vector.y};
}

Vector3 Normalize(const Vector3& v) {
	float len = Length(v);
	return {v.x / len, v.y / len, v.z / len};
}

Vector3 Cross(const Vector3& v1, const Vector3& v2) { return {v1.y * v2.z - v1.z * v2.y, v1.z * v2.x - v1.x * v2.z, v1.x * v2.y - v1.y * v2.x}; }

void DrawPlane(const Plane& plane, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	// 平面の中心点（法線方向に distance だけ離れた位置）
	Vector3 center = {plane.normal.x * plane.distance, plane.normal.y * plane.distance, plane.normal.z * plane.distance};

	// 平面と垂直な2つのベクトルを作る
	Vector3 tangent = Normalize(Perpendicular(plane.normal));
	Vector3 bitangent = Normalize(Cross(plane.normal, tangent));

	// 大きめのサイズで四角を作成（調整可）
	float halfSize = 2.0f;
	Vector3 corners[4];
	corners[0] = Add(Add(center, {tangent.x * halfSize, tangent.y * halfSize, tangent.z * halfSize}), {bitangent.x * halfSize, bitangent.y * halfSize, bitangent.z * halfSize});
	corners[1] = Add(Add(center, {-tangent.x * halfSize, -tangent.y * halfSize, -tangent.z * halfSize}), {bitangent.x * halfSize, bitangent.y * halfSize, bitangent.z * halfSize});
	corners[2] = Add(Add(center, {-tangent.x * halfSize, -tangent.y * halfSize, -tangent.z * halfSize}), {-bitangent.x * halfSize, -bitangent.y * halfSize, -bitangent.z * halfSize});
	corners[3] = Add(Add(center, {tangent.x * halfSize, tangent.y * halfSize, tangent.z * halfSize}), {-bitangent.x * halfSize, -bitangent.y * halfSize, -bitangent.z * halfSize});

	// 画面座標に変換
	for (int i = 0; i < 4; i++) {
		corners[i] = Transform(Transform(corners[i], viewProjectionMatrix), viewportMatrix);
	}

	// 線で四角形を描く
	for (int i = 0; i < 4; i++) {
		int next = (i + 1) % 4;
		Novice::DrawLine(static_cast<int>(corners[i].x), static_cast<int>(corners[i].y), static_cast<int>(corners[next].x), static_cast<int>(corners[next].y), color);
	}
}

void DrawTriangle(const Triangle& triangle, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	for (int i = 0; i < 3; ++i) {
		Vector3 p1 = Transform(Transform(triangle.vertices[i], viewProjectionMatrix), viewportMatrix);
		Vector3 p2 = Transform(Transform(triangle.vertices[(i + 1) % 3], viewProjectionMatrix), viewportMatrix);
		Novice::DrawLine(static_cast<int>(p1.x), static_cast<int>(p1.y), static_cast<int>(p2.x), static_cast<int>(p2.y), color);
	}
}

void DrawAABB(const AABB& aabb, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	// 8頂点を求める
	Vector3 corners[8] = {
	    {aabb.min.x, aabb.min.y, aabb.min.z},
        {aabb.max.x, aabb.min.y, aabb.min.z},
        {aabb.min.x, aabb.max.y, aabb.min.z},
        {aabb.max.x, aabb.max.y, aabb.min.z},
	    {aabb.min.x, aabb.min.y, aabb.max.z},
        {aabb.max.x, aabb.min.y, aabb.max.z},
        {aabb.min.x, aabb.max.y, aabb.max.z},
        {aabb.max.x, aabb.max.y, aabb.max.z},
	};

	// 各頂点をスクリーン座標に変換
	for (int i = 0; i < 8; ++i) {
		corners[i] = Transform(Transform(corners[i], viewProjectionMatrix), viewportMatrix);
	}

	// 線を引く（12本）
	const int edges[12][2] = {
	    {0, 1},
        {1, 3},
        {3, 2},
        {2, 0}, // 底面
	    {4, 5},
        {5, 7},
        {7, 6},
        {6, 4}, // 上面
	    {0, 4},
        {1, 5},
        {2, 6},
        {3, 7}  // 側面
	};

	for (int i = 0; i < 12; ++i) {
		const Vector3& p1 = corners[edges[i][0]];
		const Vector3& p2 = corners[edges[i][1]];
		Novice::DrawLine(static_cast<int>(p1.x), static_cast<int>(p1.y), static_cast<int>(p2.x), static_cast<int>(p2.y), color);
	}
}

void DrawSphere(const Vector3& center, float radius, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	const uint32_t kSubdivision = 10;
	const float kLatEvery = static_cast<float>(M_PI) / static_cast<float>(kSubdivision);
	const float kLonEvery = static_cast<float>(2.0f * M_PI) / static_cast<float>(kSubdivision);

	for (uint32_t latIndex = 0; latIndex < kSubdivision; ++latIndex) {
		float lat = -static_cast<float>(M_PI) / 2.0f + kLatEvery * latIndex;
		for (uint32_t lonIndex = 0; lonIndex < kSubdivision; ++lonIndex) {
			float lon = kLonEvery * lonIndex;

			// 緯線
			Vector3 a = {center.x + radius * cosf(lat) * cosf(lon), center.y + radius * sinf(lat), center.z + radius * cosf(lat) * sinf(lon)};
			Vector3 b = {center.x + radius * cosf(lat + kLatEvery) * cosf(lon), center.y + radius * sinf(lat + kLatEvery), center.z + radius * cosf(lat + kLatEvery) * sinf(lon)};
			// 経線
			Vector3 c = {center.x + radius * cosf(lat) * cosf(lon + kLonEvery), center.y + radius * sinf(lat), center.z + radius * cosf(lat) * sinf(lon + kLonEvery)};

			a = Transform(Transform(a, viewProjectionMatrix), viewportMatrix);
			b = Transform(Transform(b, viewProjectionMatrix), viewportMatrix);
			c = Transform(Transform(c, viewProjectionMatrix), viewportMatrix);

			Novice::DrawLine(static_cast<int>(a.x), static_cast<int>(a.y), static_cast<int>(b.x), static_cast<int>(b.y), color);
			Novice::DrawLine(static_cast<int>(a.x), static_cast<int>(a.y), static_cast<int>(c.x), static_cast<int>(c.y), color);
		}
	}
}

void UpdateCamera(Vector3& cameraTranslate, Vector3& cameraRotate, const char* keys) {
	const float kMoveSpeed = 0.03f;
	const float kRotateSpeed = 0.005f;

	// 回転から前方向・右方向を計算（Y軸回転のみ考慮）
	float sinY = sinf(cameraRotate.y);
	float cosY = cosf(cameraRotate.y);

	Vector3 forward = {sinY, 0.0f, cosY}; // Z+方向が前
	Vector3 right = {cosY, 0.0f, -sinY};  // X+方向が右

	// キーによる移動
	if (keys[DIK_W]) {
		cameraTranslate.x += forward.x * kMoveSpeed;
		cameraTranslate.z += forward.z * kMoveSpeed;
	}
	if (keys[DIK_S]) {
		cameraTranslate.x -= forward.x * kMoveSpeed;
		cameraTranslate.z -= forward.z * kMoveSpeed;
	}
	if (keys[DIK_D]) {
		cameraTranslate.x += right.x * kMoveSpeed;
		cameraTranslate.z += right.z * kMoveSpeed;
	}
	if (keys[DIK_A]) {
		cameraTranslate.x -= right.x * kMoveSpeed;
		cameraTranslate.z -= right.z * kMoveSpeed;
	}
	if (keys[DIK_E]) {
		cameraTranslate.y += kMoveSpeed;
	}
	if (keys[DIK_Q]) {
		cameraTranslate.y -= kMoveSpeed;
	}

	// 回転（矢印キー）
	if (keys[DIK_UP]) {
		cameraRotate.x -= kRotateSpeed;
	}
	if (keys[DIK_DOWN]) {
		cameraRotate.x += kRotateSpeed;
	}
	if (keys[DIK_LEFT]) {
		cameraRotate.y -= kRotateSpeed;
	}
	if (keys[DIK_RIGHT]) {
		cameraRotate.y += kRotateSpeed;
	}

	// マウス回転（右ドラッグ）
	int mouseX, mouseY;
	Novice::GetMousePosition(&mouseX, &mouseY);
	static int prevMouseX = mouseX;
	static int prevMouseY = mouseY;

	if (Novice::IsPressMouse(1)) {
		int dx = mouseX - prevMouseX;
		int dy = mouseY - prevMouseY;
		cameraRotate.y += dx * 0.01f;
		cameraRotate.x += dy * 0.01f;
	}

	prevMouseX = mouseX;
	prevMouseY = mouseY;

	// 上下回転は制限（90度超えないように）
	cameraRotate.x = std::clamp(cameraRotate.x, -1.57f, 1.57f);
}

//=== OBB描画関数 ===//
void DrawOBB(const Vector3& size, const Matrix4x4& worldMatrix, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	// 8頂点をローカル空間で定義
	Vector3 localCorners[8] = {
	    {-size.x, -size.y, -size.z},
        {size.x,  -size.y, -size.z},
        {-size.x, size.y,  -size.z},
        {size.x,  size.y,  -size.z},
	    {-size.x, -size.y, size.z },
        {size.x,  -size.y, size.z },
        {-size.x, size.y,  size.z },
        {size.x,  size.y,  size.z },
	};

	// ワールド空間→スクリーン空間
	for (int i = 0; i < 8; ++i) {
		localCorners[i] = Transform(localCorners[i], worldMatrix);
		localCorners[i] = Transform(localCorners[i], viewProjectionMatrix);
		localCorners[i] = Transform(localCorners[i], viewportMatrix);
	}

	// 辺を描画
	const int indices[12][2] = {
	    {0, 1},
        {1, 3},
        {3, 2},
        {2, 0},
        {4, 5},
        {5, 7},
        {7, 6},
        {6, 4},
        {0, 4},
        {1, 5},
        {2, 6},
        {3, 7}
    };

	for (int i = 0; i < 12; ++i) {
		Novice::DrawLine(
		    static_cast<int>(localCorners[indices[i][0]].x), static_cast<int>(localCorners[indices[i][0]].y), static_cast<int>(localCorners[indices[i][1]].x),
		    static_cast<int>(localCorners[indices[i][1]].y), color);
	}
}

Vector3 Lerp(const Vector3& v1, const Vector3& v2, float t) {
	Vector3 point1;
	Vector3 point2;
	point1 = {t * v1.x, t * v1.y, t * v1.z};
	point2 = {(1.0f - t) * v2.x, (1.0f - t) * v2.y, (1.0f - t) * v2.z};
	return {point1.x + point2.x, point1.y + point2.y, point1.z + point2.z};
}

Vector3 Bezier(const Vector3& p0, const Vector3& p1, const Vector3& p2, float t) {
	Vector3 point01;
	Vector3 point12;

	point01 = Lerp(p0, p1, t);
	point12 = Lerp(p1, p2, t);

	return Lerp(point01, point12, t);
}

void DrawBezier(const Vector3& controlPoint0, const Vector3& controlPoint1, const Vector3& controlPoint2, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {
	Vector3 bezier1;
	Vector3 bezier2;
	Vector3 p1;
	Vector3 p2;
	float divide = 32.0f;

	for (float index = 0.0f; index < divide; index++) {
		float t0 = index / divide;
		float t1 = (index + 1.0f) / divide;

		bezier1 = Bezier(controlPoint0, controlPoint1, controlPoint2, t0);
		bezier2 = Bezier(controlPoint0, controlPoint1, controlPoint2, t1);
		p1 = Transform(Transform(bezier1, viewProjectionMatrix), viewportMatrix);
		p2 = Transform(Transform(bezier2, viewProjectionMatrix), viewportMatrix);
		Novice::DrawLine(static_cast<int>(p1.x), static_cast<int>(p1.y), static_cast<int>(p2.x), static_cast<int>(p2.y), color);
	}
}

/*------------------２項演算子----------------------*/
Vector3 operator+(const Vector3& v1, const Vector3& v2) { return Add(v1, v2); }

Vector3 operator-(const Vector3& v1, const Vector3& v2) { return Subtract(v1, v2); }

Vector3 operator*(float s, const Vector3& v) { return Multiply(s, v); }

Vector3 operator*(const Vector3& v, float s) {
	return Multiply(s, v); // 逆順でも使えるように同じ実装
}

Vector3 operator/(const Vector3& v, float s) {
	float inv = 1.0f / s;
	return Multiply(inv, v);
}

Matrix4x4 operator+(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result = MatrixAdd(m1, m2);
	return result;
}

Matrix4x4 operator-(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result = MatrixSubtract(m1, m2);
	return result;
}

Matrix4x4 operator*(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result = MatrixMultiply(m1, m2);
	return result;
}
/*-------------------------------------------------------*/

/*-------------------------単項演算子-------------------------------*/
Vector3 operator-(const Vector3& v) { return {-v.x, -v.y, -v.z}; }

Vector3 operator+(const Vector3& v) { return v; }
/*----------------------------------------------------------------*/

// スケール行列（コサイン版）
Matrix3x3 ScaleCos(Vector3 scale) {
	Matrix3x3 result;
	result.m[0][0] = cosf(scale.x);
	result.m[0][1] = 0.0f;
	result.m[0][2] = 0.0f;
	result.m[1][0] = 0.0f;
	result.m[1][1] = cosf(scale.y);
	result.m[1][2] = 0.0f;
	result.m[2][0] = 0.0f;
	result.m[2][1] = 0.0f;
	result.m[2][2] = cosf(scale.z);
	return result;
}

// 1x3行列と3x1行列の内積
Matrix1x1 product(const Matrix1x3& m1, const Matrix3x1& m2) {
	Matrix1x1 result;
	result.m[0][0] = m1.m[0][0] * m2.m[0][0] + m1.m[0][1] * m2.m[1][0] + m1.m[0][2] * m2.m[2][0];
	return result;
}

// 単位ベクトルの射影行列
Matrix3x3 VectorProjection(const Vector3& v) {
	Matrix3x3 result;
	result.m[0][0] = v.x * v.x;
	result.m[0][1] = v.x * v.y;
	result.m[0][2] = v.x * v.z;
	result.m[1][0] = v.y * v.x;
	result.m[1][1] = v.y * v.y;
	result.m[1][2] = v.y * v.z;
	result.m[2][0] = v.z * v.x;
	result.m[2][1] = v.z * v.y;
	result.m[2][2] = v.z * v.z;
	return result;
}

// ベクトルのクロス積行列
Matrix3x3 CrossProductMatrix(const Vector3& v) {
	Matrix3x3 result;
	result.m[0][0] = 0.0f;
	result.m[0][1] = -v.z;
	result.m[0][2] = v.y;
	result.m[1][0] = v.z;
	result.m[1][1] = 0.0f;
	result.m[1][2] = -v.x;
	result.m[2][0] = -v.y;
	result.m[2][1] = v.x;
	result.m[2][2] = 0.0f;
	return result;
}

Matrix4x4 MakeRotateAxisMatrix(const Vector3& axis, float radian) {
	Matrix4x4 result;
	Matrix3x3 identity;
	identity.m[0][0] = 1.0f;
	identity.m[0][1] = 0.0f;
	identity.m[0][2] = 0.0f;
	identity.m[1][0] = 0.0f;
	identity.m[1][1] = 1.0f;
	identity.m[1][2] = 0.0f;
	identity.m[2][0] = 0.0f;
	identity.m[2][1] = 0.0f;
	identity.m[2][2] = 1.0f;
	Matrix3x3 projection = VectorProjection(axis);
	Matrix3x3 crossProduct = CrossProductMatrix(axis);
	float cosTheta = cosf(radian);
	float sinTheta = sinf(radian);
	Matrix3x3 rotation3x3;
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < 3; ++j) {
			rotation3x3.m[i][j] = cosTheta * identity.m[i][j] + (1 - cosTheta) * projection.m[i][j] + (-sinTheta) * crossProduct.m[i][j];
		}
	}
	// 3x3行列を4x4行列に変換
	result.m[0][0] = rotation3x3.m[0][0];
	result.m[0][1] = rotation3x3.m[0][1];
	result.m[0][2] = rotation3x3.m[0][2];
	result.m[0][3] = 0.0f;
	result.m[1][0] = rotation3x3.m[1][0];
	result.m[1][1] = rotation3x3.m[1][1];
	result.m[1][2] = rotation3x3.m[1][2];
	result.m[1][3] = 0.0f;
	result.m[2][0] = rotation3x3.m[2][0];
	result.m[2][1] = rotation3x3.m[2][1];
	result.m[2][2] = rotation3x3.m[2][2];
	result.m[2][3] = 0.0f;
	result.m[3][0] = 0.0f;
	result.m[3][1] = 0.0f;
	result.m[3][2] = 0.0f;
	result.m[3][3] = 1.0f;
	return result;
}

Matrix4x4 DirectionToDirection(const Vector3& from, const Vector3& to) {
	// 単位化
	Vector3 u = Normalize(from);
	Vector3 v = Normalize(to);

	const float eps = 1e-6f;

	// cosθ = u・v
	float cosTheta = Dot(u, v);

	// u==v（無回転）
	if (cosTheta > 1.0f - eps) {
		Matrix4x4 I{};
		I.m[0][0] = 1.0f;
		I.m[0][1] = 0.0f;
		I.m[0][2] = 0.0f;
		I.m[0][3] = 0.0f;
		I.m[1][0] = 0.0f;
		I.m[1][1] = 1.0f;
		I.m[1][2] = 0.0f;
		I.m[1][3] = 0.0f;
		I.m[2][0] = 0.0f;
		I.m[2][1] = 0.0f;
		I.m[2][2] = 1.0f;
		I.m[2][3] = 0.0f;
		I.m[3][0] = 0.0f;
		I.m[3][1] = 0.0f;
		I.m[3][2] = 0.0f;
		I.m[3][3] = 1.0f;
		return I;
	}

	// u==-v（180度回転）
	if (cosTheta < -1.0f + eps) {
		Vector3 n{};
		if (fabsf(u.x) > eps || fabsf(u.y) > eps) {
			n = Vector3{u.y, -u.x, 0.0f};
		} else {
			n = Vector3{u.z, 0.0f, -u.x};
		}
		n = Normalize(n);

		// 180度回転
		return MakeRotateAxisMatrix(n, static_cast<float>(M_PI));
	}

	// n = normalize(u×v)
	Vector3 axis = Cross(u, v);
	float sinTheta = Length(axis); // ||u×v|| = sinθ
	axis = axis / sinTheta;        // normalize

	// 任意軸回転にぶちこむ
	float theta = atan2f(sinTheta, cosTheta);
	return MakeRotateAxisMatrix(axis, theta);
}

Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs) {
	Quaternion result;
	result.w = lhs.w * rhs.w - lhs.x * rhs.x - lhs.y * rhs.y - lhs.z * rhs.z;
	result.x = lhs.w * rhs.x + lhs.x * rhs.w + lhs.y * rhs.z - lhs.z * rhs.y;
	result.y = lhs.w * rhs.y - lhs.x * rhs.z + lhs.y * rhs.w + lhs.z * rhs.x;
	result.z = lhs.w * rhs.z + lhs.x * rhs.y - lhs.y * rhs.x + lhs.z * rhs.w;
	return result;
}

Quaternion IdentityQuaternion() {
	Quaternion result;
	result.x = 0.0f;
	result.y = 0.0f;
	result.z = 0.0f;
	result.w = 1.0f;
	return result;
}

Quaternion Conjugate(const Quaternion& quaternion) {
	Quaternion result;
	result.x = -quaternion.x;
	result.y = -quaternion.y;
	result.z = -quaternion.z;
	result.w = quaternion.w;
	return result;
}

float Norm(const Quaternion& quaternion) { return sqrtf(quaternion.x * quaternion.x + quaternion.y * quaternion.y + quaternion.z * quaternion.z + quaternion.w * quaternion.w); }

Quaternion Normalize(const Quaternion& quaternion) {
	float norm = Norm(quaternion);
	Quaternion result;
	result.x = quaternion.x / norm;
	result.y = quaternion.y / norm;
	result.z = quaternion.z / norm;
	result.w = quaternion.w / norm;
	return result;
}

Quaternion Inverse(const Quaternion& quaternion) {
	Quaternion conjugate = Conjugate(quaternion);
	float norm = Norm(quaternion);
	Quaternion result;
	result.x = conjugate.x / (norm * norm);
	result.y = conjugate.y / (norm * norm);
	result.z = conjugate.z / (norm * norm);
	result.w = conjugate.w / (norm * norm);
	return result;
}

Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle) {
	Quaternion result;
	float halfAngle = angle * 0.5f;
	float sinHalfAngle = sinf(halfAngle);
	result.x = axis.x * sinHalfAngle;
	result.y = axis.y * sinHalfAngle;
	result.z = axis.z * sinHalfAngle;
	result.w = cosf(halfAngle);
	return Normalize(result);
}

Vector3 RotateVector(const Vector3& vector, const Quaternion& quaternion) {
	Quaternion p;
	p.x = vector.x;
	p.y = vector.y;
	p.z = vector.z;
	p.w = 0.0f;
	Quaternion qConjugate = Conjugate(quaternion);
	Quaternion rotatedP = Multiply(Multiply(quaternion, p), qConjugate);
	Vector3 result;
	result.x = rotatedP.x;
	result.y = rotatedP.y;
	result.z = rotatedP.z;
	return result;
}

Matrix4x4 MakeRotateMatrix(const Quaternion& quaternion) {
	Matrix4x4 result;
	float xx = quaternion.x * quaternion.x;
	float yy = quaternion.y * quaternion.y;
	float zz = quaternion.z * quaternion.z;
	float ww = quaternion.w * quaternion.w;
	float xy = quaternion.x * quaternion.y;
	float xz = quaternion.x * quaternion.z;
	float yz = quaternion.y * quaternion.z;
	float wx = quaternion.w * quaternion.x;
	float wy = quaternion.w * quaternion.y;
	float wz = quaternion.w * quaternion.z;
	result.m[0][0] = ww + xx - yy - zz;
	result.m[0][1] = 2.0f * (xy + wz);
	result.m[0][2] = 2.0f * (xz - wy);
	result.m[0][3] = 0.0f;
	result.m[1][0] = 2.0f * (xy - wz);
	result.m[1][1] = ww - xx + yy - zz;
	result.m[1][2] = 2.0f * (yz + wx);
	result.m[1][3] = 0.0f;
	result.m[2][0] = 2.0f * (xz + wy);
	result.m[2][1] = 2.0f * (yz - wx);
	result.m[2][2] = ww - xx - yy + zz;
	result.m[2][3] = 0.0f;
	result.m[3][0] = 0.0f;
	result.m[3][1] = 0.0f;
	result.m[3][2] = 0.0f;
	result.m[3][3] = 1.0f;
	return result;
}

void MatrixScreenPrintf(int x, int y, const Matrix4x4& matrix, const char* label) {
	for (int row = 0; row < 4; ++row) {
		for (int column = 0; column < 4; ++column) {
			Novice::ScreenPrintf(x + column * kColumnWidth + 20, y + row * kRowHeight + 20, "%6.03f", matrix.m[row][column]);
		}
		Novice::ScreenPrintf(x, y, "%s", label);
	}
}

void QuaternionScreenPrintf(int x, int y, const Quaternion& quaternion, const char* label) {
	Novice::ScreenPrintf(x + kColumnWidth * 0, y, "%6.02f", quaternion.x);
	Novice::ScreenPrintf(x + kColumnWidth * 1, y, "%6.02f", quaternion.y);
	Novice::ScreenPrintf(x + kColumnWidth * 2, y, "%6.02f", quaternion.z);
	Novice::ScreenPrintf(x + kColumnWidth * 3, y, "%6.02f", quaternion.w);
	Novice::ScreenPrintf(x + kColumnWidth * 4 + 20, y, "%s", label);
}

void VectorScreenPrintf(int x, int y, const Vector3& vector, const char* label) {
	Novice::ScreenPrintf(x + kColumnWidth * 0, y, "%6.02f", vector.x);
	Novice::ScreenPrintf(x + kColumnWidth * 1, y, "%6.02f", vector.y);
	Novice::ScreenPrintf(x + kColumnWidth * 2, y, "%6.02f", vector.z);
	Novice::ScreenPrintf(x + kColumnWidth * 3 + 20, y, "%s", label);
}

Quaternion Slerp(const Quaternion& q1, const Quaternion& q2, float t) {
	// 内積を計算
	float dot = q1.x * q2.x + q1.y * q2.y + q1.z * q2.z + q1.w * q2.w;
	// 反転が必要か確認
	Quaternion q2Copy = q2;
	if (dot < 0.0f) {
		dot = -dot;
		q2Copy.x = -q2Copy.x;
		q2Copy.y = -q2Copy.y;
		q2Copy.z = -q2Copy.z;
		q2Copy.w = -q2Copy.w;
	}
	const float threshold = 0.9995f;
	if (dot > threshold) {
		// 線形補間で十分
		Quaternion result;
		result.x = (1.0f - t) * q1.x + t * q2Copy.x;
		result.y = (1.0f - t) * q1.y + t * q2Copy.y;
		result.z = (1.0f - t) * q1.z + t * q2Copy.z;
		result.w = (1.0f - t) * q1.w + t * q2Copy.w;
		return Normalize(result);
	}
	// θを計算
	float theta_0 = acosf(dot);
	float sinTheta_0 = sinf(theta_0);
	float theta = theta_0 * t;
	float sinTheta = sinf(theta);
	float s0 = cosf(theta) - dot * sinTheta / sinTheta_0;
	float s1 = sinTheta / sinTheta_0;
	Quaternion result;
	result.x = s0 * q1.x + s1 * q2Copy.x;
	result.y = s0 * q1.y + s1 * q2Copy.y;
	result.z = s0 * q1.z + s1 * q2Copy.z;
	result.w = s0 * q1.w + s1 * q2Copy.w;
	return result;
}
