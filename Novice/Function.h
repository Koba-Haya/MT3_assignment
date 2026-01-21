#pragma once
#include "Type.h"
#include <Novice.h>
#include <cmath>
#define _USE_MATH_DEFINES
#include <algorithm>
#include <assert.h>
#include <math.h>

//===========================
//          MT3
//===========================

/// <summary>
/// 加算
/// </summary>
/// <param name="v1">加算するベクトル１</param>
/// <param name="v2">加算するベクトル２</param>
/// <returns>加算合計ベクトル</returns>
Vector3 Add(const Vector3& v1, const Vector3& v2);

/// <summary>
/// 減算
/// </summary>
/// <param name="v1">減算するベクトル１</param>
/// <param name="v2">減算するベクトル２</param>
/// <returns>減算合計ベクトル</returns>
Vector3 Subtract(const Vector3& v1, const Vector3& v2);

Vector3 Multiply(float& s, const Vector3& v);

/// <summary>
/// 透視投影行列
/// </summary>
/// <param name="fovY">画角Y</param>
/// <param name="aspectRatio">アスペクト比</param>
/// <param name="nearClip">近平面への距離</param>
/// <param name="farClip">遠平面への距離</param>
/// <returns>切り取る範囲</returns>
Matrix4x4 MakePerspectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip);

/// <summary>
/// ビューポート変換行列
/// </summary>
/// <param name="left">左座標</param>
/// <param name="top">上座標</param>
/// <param name="width">幅</param>
/// <param name="height">高さ</param>
/// <param name="minDepth">最小深度値</param>
/// <param name="maxDepth">最大深度値</param>
/// <returns>スクリーン座標系</returns>
Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height, float minDepth, float maxDepth);

/// <summary>
/// 平行移動行列
/// </summary>
/// <param name="translate">移動量</param>
/// <returns>変換結果</returns>
Matrix4x4 MakeRotateXMatrix(float radian);

/// <summary>
/// 回転行列Y
/// </summary>
/// <param name="radian">回転量</param>
/// <returns>変換結果</returns>
Matrix4x4 MakeRotateYMatrix(float radian);

/// <summary>
/// 回転行列Z
/// </summary>
/// <param name="radian">回転量</param>
/// <returns>変換結果</returns>
Matrix4x4 MakeRotateZMatrix(float radian);

/// <summary>
/// 3次元アフィン変換行列
/// </summary>
/// <param name="scale">拡縮</param>
/// <param name="rotate">回転</param>
/// <param name="translate">移動</param>
/// <returns>変換結果</returns>
Matrix4x4 MakeAffineMatrix(Vector3 scale, Vector3 rotate, Vector3 translate);

/// <summary>
/// 変換行列
/// </summary>
/// <param name="vector">次元</param>
/// <param name="matrix">行列</param>
/// <returns>変換後行列</returns>
Vector3 Transform(const Vector3& vector, const Matrix4x4& matrix);

/// <summary>
/// 逆行列
/// </summary>
/// <param name="m">変換される行列</param>
/// <returns>変換結果</returns>
Matrix4x4 Inverse(const Matrix4x4& m);

/// <summary>
/// 行列の和
/// </summary>
/// <param name="m1">計算される行列1</param>
/// <param name="m2">計算される行列2</param>
/// <returns>計算結果</returns>
Matrix4x4 MatrixAdd(const Matrix4x4& m1, const Matrix4x4& m2);

/// <summary>
/// 行列の差
/// </summary>
/// <param name="m1">計算される行列1</param>
/// <param name="m2">計算される行列2</param>
/// <returns>計算結果</returns>
Matrix4x4 MatrixSubtract(const Matrix4x4& m1, const Matrix4x4& m2);

/// <summary>
/// 行列の積
/// </summary>
/// <param name="m1">計算される行列1</param>
/// <param name="m2">計算される行列2</param>
/// <returns>計算結果</returns>
Matrix4x4 MatrixMultiply(const Matrix4x4& m1, const Matrix4x4& m2);

/// <summary>
/// グリッド描画関数
/// </summary>
/// <param name="viewProjectionMatrix">ビュー・射影行列</param>
/// <param name="viewportMatrix">ビューポート変換行列</param>
void DrawGrid(const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix);

/// <summary>
/// スフィア描画関数
/// </summary>
/// <param name="center">中心座標</param>
/// <param name="radius">半径</param>
/// <param name="viewProjectionMatrix">ビュー・射影行列</param>
/// <param name="viewportMatrix">ビューポート変換行列</param>
/// <param name="color">色</param>
void DrawSegment(const Vector3& origin, const Vector3& diff, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);

/// <summary>
/// 長さ（ノルム）
/// </summary>
/// <param name="v">ベクトル</param>
/// <returns>長さ</returns>
float Length(const Vector3& v);

/// <summary>
/// 内積
/// </summary>
/// <param name="v1">計算されるベクトル１</param>
/// <param name="v2">計算されるベクトル２</param>
/// <returns>合計値</returns>
float Dot(const Vector3& v1, const Vector3& v2);

// 球とOBBの当たり判定関数
bool IsCollision(const AABB& aabb, const Segment& segment);

bool IsCollisionOBBLine(const OBB& obb, const Matrix4x4& obbWorldMatrix, const Segment& worldsegment);

Vector3 Perpendicular(const Vector3& vector);

Vector3 Normalize(const Vector3& v);

Vector3 Cross(const Vector3& v1, const Vector3& v2);

void DrawPlane(const Plane& plane, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);

void DrawTriangle(const Triangle& triangle, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);

void DrawAABB(const AABB& aabb, const Matrix4x4& viewprojectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);

/// <summary>
/// スフィア描画関数
/// </summary>
/// <param name="center">中心座標</param>
/// <param name="radius">半径</param>
/// <param name="viewProjectionMatrix">ビュー・射影行列</param>
/// <param name="viewportMatrix">ビューポート変換行列</param>
/// <param name="color">色</param>
void DrawSphere(const Vector3& center, float radius, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);

//=== OBB描画関数 ===//
void DrawOBB(const Vector3& size, const Matrix4x4& worldMatrix, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);

void UpdateCamera(Vector3& cameraTranslate, Vector3& cameraRotate, const char* keys);

Vector3 Lerp(const Vector3& v1, const Vector3& v2, float t);

void DrawBezier(const Vector3& controlPoint0, const Vector3& controlPoint1, const Vector3& controlPoint2, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color);

/*------------------２項演算子----------------------*/
Vector3 operator+(const Vector3& v1, const Vector3& v2);

Vector3 operator-(const Vector3& v1, const Vector3& v2);

Vector3 operator*(float s, const Vector3& v);

Vector3 operator*(const Vector3& v, float s);

Vector3 operator/(const Vector3& v, float s);

Matrix4x4 operator+(const Matrix4x4& m1, const Matrix4x4& m2);

Matrix4x4 operator-(const Matrix4x4& m1, const Matrix4x4& m2);

Matrix4x4 operator*(const Matrix4x4& m1, const Matrix4x4& m2);
/*-------------------------------------------------------*/

/*-------------------------単項演算子-------------------------------*/
Vector3 operator-(const Vector3& v);

Vector3 operator+(const Vector3& v);
/*----------------------------------------------------------------*/

//===========================
//          MT4
//===========================

/// <summary>
/// スケーリングコサイン行列の作成
/// </summary>
/// <param name="scale">スケールベクトル</param>
Matrix3x3 ScaleCos(Vector3 scale);

/// <summary>
/// ベクトルの射影行列の作成
/// </summary>
/// <param name="v">ベクトル</param>
Matrix3x3 VectorProjection(const Vector3& v);

/// <summary>
/// クロス積の表現行列
/// </summary>
/// <param name="v">ベクトル</param>
Matrix3x3 CrossProductMatrix(const Vector3& v);

/// <summary>
/// 任意軸回転行列の作成関数
/// </summary>
/// <param name="axis">回転軸（単位ベクトル）</param>
/// <param name="radian">回転角（ラジアン）</param>
Matrix4x4 MakeRotateAxisMatrix(const Vector3& axis, float radian);

/// <summary>
/// 方向ベクトルから方向ベクトルへの回転行列の作成関数
/// </summary>
/// <param name="from">変換前の方向ベクトル</param>
/// <param name="to">変換後の方向ベクトル</param>
/// <returns>回転行列</returns>
Matrix4x4 DirectionToDirection(const Vector3& from, const Vector3& to);

/// <summary>
/// Quaternionの積
/// </summary>
/// <param name="lhs">左辺Quaternion</param>
/// <param name="rhs">右辺Quaternion</param>
/// <returns>積Quaternion</returns>
Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs);

/// <summary>
/// 単位Quaternionを返す
/// </summary>
/// <returns>単位Quaternion</returns>
Quaternion IdentityQuaternion();

/// <summary>
/// 共役Quaternionを返す
/// </summary>
/// <param name="q">対象のQuaternion</param>
/// <returns>共役Quaternion</returns>
Quaternion Conjugate(const Quaternion& quaternion);

/// <summary>
/// ノルムを返す
/// </summary>
/// <param name="quaternion">対象のQuaternion</param>
/// <returns>ノルム</returns>
float Norm(const Quaternion& quaternion);

/// <summary>
/// 正規化されたQuaternionを返す
/// </summary>
/// <param name="quaternion">対象のQuaternion</param>
/// <returns>正規化されたQuaternion</returns>
Quaternion Normalize(const Quaternion& quaternion);

/// <summary>
/// 逆Quaternionを返す
/// </summary>
/// <param name="quaternion">対象のQuaternion</param>
/// <returns>逆Quaternion</returns>
Quaternion Inverse(const Quaternion& quaternion);

/// <summary>
/// 軸と角度から回転Quaternionを作成する
/// </summary>
/// <param name="axis">回転軸（単位ベクトル）</param>
/// <param name="angle">回転角（ラジアン）</param>
/// <returns>回転Quaternion</returns>
Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle);

/// <summary>
/// ベクトルをQuaternionで回転させる
/// </summary>
/// <param name="vector">回転させるベクトル</param>
/// <param name="quaternion">回転Quaternion</param>
/// <returns>回転後のベクトル</returns>
Vector3 RotateVector(const Vector3& vector, const Quaternion& quaternion);

/// <summary>
/// Quaternionから回転行列を作成する
/// </summary>
/// <param name="quaternion">回転Quaternion</param>
/// <returns>回転行列</returns>
Matrix4x4 MakeRotateMatrix(const Quaternion& quaternion);

/// <summary>
/// 行列描画関数
/// </summary>
/// <param name="x">X座標</param>
/// <param name="y">Y座標</param>
/// <param name="matrix">描画する行列</param>
/// <param name="label">行列識別</param>
void MatrixScreenPrintf(int x, int y, const Matrix4x4& matrix, const char* label);

/// <summary>
/// Quaternion描画関数
/// </summary>
/// <param name="x">X座標</param>
/// <param name="y">Y座標</param>
/// <param name="quaternion">描画するQuaternion</param>
void QuaternionScreenPrintf(int x, int y, const Quaternion& quaternion, const char* label);

/// <summary>
/// ベクトル描画関数
/// </summary>
/// <param name="x">X座標</param>
/// <param name="y">Y座標</param>
/// <param name="vector">描画するベクトル</param>
void VectorScreenPrintf(int x, int y, const Vector3& vector, const char* label);

/// <summary>
/// 球面線形補間関数
/// </summary>
/// <param name="q1">開始Quaternion</param>
/// <param name="q2">終了Quaternion</param>
/// <param name="t">補間パラメータ（0.0〜1.0）</param>
/// <returns>補間結果Quaternion</returns>
Quaternion Slerp(const Quaternion& q1, const Quaternion& q2, float t);