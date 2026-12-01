#pragma once
#include <numbers>
#include <cmath>
#include <algorithm>
//#include <math.h>

#include "Novice.h"

class Function {
};

const float deltaTime = 1.0f / 60.0f;

const float halfPi = std::numbers::pi_v<float> / 2.0f;

static const int kWindowWidth = 1280;
static const int kWindowHeight = 720;

static const int kRowHeight = 20;
static const int kColumnWidth = 60;

struct Vector2 {
	float x;
	float y;
};

struct Vector3 {
	float x;
	float y;
	float z;

	// constructor
	Vector3(float x = 0.0f, float y = 0.0f, float z = 0.0f) : x(x), y(y), z(z) {}

	// Put Compound Assignment Operators inside the class
	Vector3& operator+=(const Vector3& v) { x += v.x; y += v.y; z += v.z; return *this; }
	Vector3& operator-=(const Vector3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
	Vector3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
	Vector3& operator/=(float s) { x /= s; y /= s; z /= s; return *this; }
};

struct Quaternion {
	float x;
	float y;
	float z;
	float w;
};

struct Spherical {
	float radius;
	float theta;
	float phi;
};

struct Matrix4x4 {
	float m[4][4];
};

struct Segment {
	Vector3 origin;
	Vector3 diff;
};

struct Capsule {
	Segment segment;
	float radius;
};

struct Sphere {
	Vector3 center;
	float radius;
};

struct Plane {
	Vector3 normal;
	float distance;
};

struct Triangle {
	Vector3 vertices[3];
};

struct AABB {
	Vector3 min;
	Vector3 max;

	void Fix() {
		if (min.x > max.x)
			std::swap(min.x, max.x);
		if (min.y > max.y)
			std::swap(min.y, max.y);
		if (min.z > max.z)
			std::swap(min.z, max.z);
	}
};

struct Spring {
	Vector3 anchor;
	float naturalLength;
	float stiffness;
	float dampingCoefficient;
};

struct Ball {
	Vector3 position;
	Vector3 velocity;
	Vector3 acceleration;
	float mass;
	float radius;
	unsigned int color;
};

struct Pendulum {
	Vector3 anchor;
	float length;
	float angle;
	float angularVelocity;
	float angularAcceleration;
};

struct ConicalPendulum {
	Vector3 anchor;
	float length;
	float halfApexAngle;
	float angle;
	float angularVelocity;
};

float Dot(const Vector3& v1, const Vector3& v2);
float Dot(const Quaternion& q0, const Quaternion& q1);

float Length(Vector2 v1, Vector2 v2);
float Length(Vector3 v1, Vector3 v2);

float f(float x);
float fPrime(float x);

Vector2 NormalizeV2(const Vector2& v);
Vector2 ToScreen(const Vector2& originPos, const Vector2& worldPos, float scale);
Vector2 Bezier(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t);
Vector2 BezierDerivative(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t);

Vector3 AddVector3(const Vector3& v1, const Vector3& v2);
Vector3 Multiply(const Vector3& v, float scalar);

Vector3 ToCartesian(const Spherical& s);
Vector3 Cross(const Vector3& v1, const Vector3& v2);
Vector3 Normalize(const Vector3& v);
Vector3 Transform(const Vector3& v, const Matrix4x4& m);
Vector3 RotateVector(const Vector3& vector, const Quaternion& quaternion);

Quaternion Add(const Quaternion& q0, const Quaternion& q1);
Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs);
Quaternion Multiply(const Quaternion& q, float scalar);
Quaternion IdentityQuaternion();
Quaternion Conjugate(const Quaternion& quaternion);
float Norm(const Quaternion& quaternion);
Quaternion Normalize(const Quaternion& quaternion);
Quaternion Inverse(const Quaternion& quaternion);
Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle);
Quaternion DirectionToDirection(const Vector3& from, const Vector3& to);
Quaternion NormalizeRotation(const Vector3& from, const Vector3& to);
Quaternion Slerp(const Quaternion& q0, const Quaternion& q1, float t);

Matrix4x4 MakeRotateMatrix(const Quaternion& quaternion);

Spherical ToSpherical(const Vector3& p);

//====================================================

void MatrixScreenPrintf(int x, int y, Matrix4x4 matrix);
void VectorScreenPrintf(int x, int y, Vector3 vector);
void QuaternionScreenPrintf(int x, int y, Quaternion quaternion);






//====================================================
// Operators
//====================================================

Vector2 operator*(float s, const Vector2& v);
Vector2 operator+(const Vector2& v1, const Vector2& v2);
Vector2 operator-(const Vector2& v1, const Vector2& v2);