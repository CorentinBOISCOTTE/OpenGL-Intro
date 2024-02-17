#pragma once

#include <math.h>
#include <iostream>
#include "Vector3D.h"

class Vector4D
{
public:
	float x;
	float y;
	float z;
	float w;

	Vector4D();
	Vector4D(float _x, float _y, float _z, float _w);
	Vector4D(float coords);
	~Vector4D() = default;

	void Print();
	void BlankPrint();

	void Opposite();
	void Invert();
	void AddNumber(float number);
	void MultiplyNumber(float number);

	float operator[](int index);
};

Vector4D Vector3DHomogeneous(Vector3D v);
Vector4D Vector4DAdd(Vector4D v1, Vector4D v2);
Vector4D Vector4DMultiply(Vector4D v1, Vector4D v2);
Vector4D Vector4DMidPoint(Vector4D v1, Vector4D v2);
float Vector4DDistance(Vector4D p1, Vector4D p2);
float Vector4DSquaredNorm(Vector4D v);
float Vector4DNorm(Vector4D v);
float Vector4DDotProduct(Vector4D v1, Vector4D v2);

Vector4D operator+(const Vector4D& v1, const Vector4D& v2);
Vector4D operator-(const Vector4D& v1, const Vector4D& v2);
Vector4D operator*(const Vector4D& v1, const Vector4D& v2);
Vector4D operator/(const Vector4D& v1, const Vector4D& v2);
Vector4D& operator+=(Vector4D& v1, Vector4D& v2);
Vector4D& operator-=(Vector4D& v1, Vector4D& v2);
Vector4D& operator*=(Vector4D& v1, Vector4D& v2);
Vector4D& operator/=(Vector4D& v1, Vector4D& v2);