#pragma once

#include <math.h>
#include <iostream>

class Vector3D
{
public:
	float x;
	float y;
	float z;

	Vector3D();
	Vector3D(float _x, float _y, float _z);
	Vector3D(float coords);
	~Vector3D() = default;

	void Print();
	void BlankPrint();

	void Opposite();
	void Invert();
	void AddNumber(float number);
	void MultiplyNumber(float number);

	float operator[](int index);
};

Vector3D Vector3DAdd(Vector3D v1, Vector3D v2);
Vector3D Vector3DMultiply(Vector3D v1, Vector3D v2);
Vector3D Vector3DMidPoint(Vector3D v1, Vector3D v2);
float Vector3DDistance(Vector3D p1, Vector3D p2);
float Vector3DSquaredNorm(Vector3D v);
float Vector3DNorm(Vector3D v);
float Vector3DDotProduct(Vector3D v1, Vector3D v2);
Vector3D Vector3DCrossProduct(Vector3D v1, Vector3D v2);
float Vector3DGetAngle(Vector3D v1, Vector3D v2);
Vector3D Vector3DRotate(Vector3D p, float thetaX, float thetaY, float thetaZ);

Vector3D operator+(const Vector3D& v1, const Vector3D& v2);
Vector3D operator-(const Vector3D& v1, const Vector3D& v2);
Vector3D operator*(const Vector3D& v1, const Vector3D& v2);
Vector3D operator/(const Vector3D& v1, const Vector3D& v2);
Vector3D& operator+=(Vector3D& v1, Vector3D& v2);
Vector3D& operator-=(Vector3D& v1, Vector3D& v2);
Vector3D& operator*=(Vector3D& v1, Vector3D& v2);
Vector3D& operator/=(Vector3D& v1, Vector3D& v2);