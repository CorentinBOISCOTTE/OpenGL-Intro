#pragma once

#include <math.h>
#include <iostream>

class Vector2D
{
public:
	float x;
	float y;

	Vector2D();
	Vector2D(float _x, float _y);
	Vector2D(float coords);
	~Vector2D() = default;

	void Print();
	void BlankPrint();

	void Opposite();
	void Invert();
	void AddNumber(float number);
	void MultiplyNumber(float number);

	float operator[](int index);
};

Vector2D Vector2DAdd(Vector2D v1, Vector2D v2);
Vector2D Vector2DMultiply(Vector2D v1, Vector2D v2);
Vector2D Vector2DMidPoint(Vector2D v1, Vector2D v2);
float Vector2DDistance(Vector2D p1, Vector2D p2);
float Vector2DSquaredNorm(Vector2D v);
float Vector2DNorm(Vector2D v);
float Vector2DDotProduct(Vector2D v1, Vector2D v2);
float Vector2DCrossProduct(Vector2D v1, Vector2D v2);
float Vector2DGetAngle(Vector2D v1, Vector2D v2);
Vector2D Vector2DRotate(Vector2D p, float theta, Vector2D anchor = Vector2D());

Vector2D operator+(const Vector2D& v1, const Vector2D& v2);
Vector2D operator-(const Vector2D& v1, const Vector2D& v2);
Vector2D operator*(const Vector2D& v1, const Vector2D& v2);
Vector2D operator/(const Vector2D& v1, const Vector2D& v2);
Vector2D& operator+=(Vector2D& v1, Vector2D& v2);
Vector2D& operator-=(Vector2D& v1, Vector2D& v2);
Vector2D& operator*=(Vector2D& v1, Vector2D& v2);
Vector2D& operator/=(Vector2D& v1, Vector2D& v2);