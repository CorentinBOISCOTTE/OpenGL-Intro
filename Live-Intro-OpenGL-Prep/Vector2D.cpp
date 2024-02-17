#include "Vector2D.h"

Vector2D::Vector2D() : x(0.f), y(0.f) {}

Vector2D::Vector2D(float _x, float _y) : x(_x), y(_y) {}

Vector2D::Vector2D(float coords) : x(coords), y(coords) {}

void Vector2D::Print()
{
	std::cout << "Vector2D : " << "x = " << x << ", y = " << y << std::endl;
}

void Vector2D::BlankPrint()
{
	std::cout << x << "  " << y << std::endl;
}

void Vector2D::Opposite()
{
	x *= -1.f;
	y *= -1.f;
}

void Vector2D::Invert()
{
	x = 1 / x;
	y = 1 / y;
}

void Vector2D::AddNumber(float number)
{
	x += number;
	y += number;
}

void Vector2D::MultiplyNumber(float number)
{
	x *= number;
	y *= number;
}

float Vector2D::operator[](int index)
{
	if (index < 0 || index > 1)
	{
		std::cout << "Error : overflow" << std::endl;
		return NULL;
	}

	if (index == 0)
		return x;
	else if (index == 1)
		return y;
}

Vector2D Vector2DAdd(Vector2D v1, Vector2D v2)
{
	Vector2D v;

	v.x = v1.x + v2.x;
	v.y = v1.y + v2.y;

	return v;
}


Vector2D Vector2DMultiply(Vector2D v1, Vector2D v2)
{
	Vector2D v;

	v.x = v1.x * v2.x;
	v.y = v1.y * v2.y;

	return v;
}

Vector2D Vector2DMidPoint(Vector2D v1, Vector2D v2)
{
	Vector2D v3;

	v3.x = (v1.x + v2.x) / 2;
	v3.y = (v1.y + v2.y) / 2;

	return v3;
}

float Vector2DDistance(Vector2D p1, Vector2D p2)
{
	float xSquared = powf(p1.x - p2.x, 2.f);
	float ySquared = powf(p1.y - p2.y, 2.f);
	float dist = sqrtf(xSquared + ySquared);

	return dist;
}

float Vector2DSquaredNorm(Vector2D v)
{
	float xSquared = powf(v.x, 2.f);
	float ySquared = powf(v.y, 2.f);
	float squaredNorm = xSquared + ySquared;

	return squaredNorm;
}

float Vector2DNorm(Vector2D v)
{
	float norm = sqrtf(Vector2DSquaredNorm(v));

	return norm;
}

float Vector2DDotProduct(Vector2D v1, Vector2D v2)
{
	float dotProduct = (v1.x * v2.x) + (v1.y * v2.y);

	return dotProduct;
}

float Vector2DCrossProduct(Vector2D v1, Vector2D v2)
{
	float crossProduct = (v1.x * v2.y) - (v2.x * v1.y);

	return crossProduct;
}

float Vector2DGetAngle(Vector2D v1, Vector2D v2)
{
	float dotProduct = Vector2DDotProduct(v1, v2);
	float v1Norm = Vector2DNorm(v1);
	float v2Norm = Vector2DNorm(v2);

	if ((v1Norm * v2Norm) <= 0.0f)
		return 0.0f;

	float angle = acosf(dotProduct / (v1Norm * v2Norm));

	return angle;
}

Vector2D Vector2DRotate(Vector2D p, float theta, Vector2D anchor)
{
	anchor.Opposite();

	Vector2D pTemp = p + anchor;

	float x = (pTemp.x * cosf(theta)) - (pTemp.y * sinf(theta));
	float y = (pTemp.x * sinf(theta)) + (pTemp.y * cosf(theta));

	Vector2D vectorRotated(x, y);
	anchor.Opposite();
	vectorRotated += anchor;

	return vectorRotated;
}

Vector2D operator+(const Vector2D& v1, const Vector2D& v2)
{
	Vector2D v;

	v = Vector2DAdd(v1, v2);

	return v;
}

Vector2D operator-(const Vector2D& v1, const Vector2D& v2)
{
	Vector2D v;
	Vector2D v3 = v2;

	v3.Opposite();
	v = Vector2DAdd(v1, v3);

	return v;
}

Vector2D operator*(const Vector2D& v1, const Vector2D& v2)
{
	Vector2D v;

	v = Vector2DMultiply(v1, v2);

	return v;
}

Vector2D operator/(const Vector2D& v1, const Vector2D& v2)
{
	Vector2D v;
	Vector2D v3 = v2;

	v3.Invert();
	v = Vector2DMultiply(v1, v3);

	return v;
}

Vector2D& operator+=(Vector2D& v1, Vector2D& v2)
{
	v1 = Vector2DAdd(v1, v2);

	return v1;
}

Vector2D& operator-=(Vector2D& v1, Vector2D& v2)
{
	v2.Opposite();

	v1 = Vector2DAdd(v1, v2);

	return v1;
}

Vector2D& operator*=(Vector2D& v1, Vector2D& v2)
{
	v1 = Vector2DMultiply(v1, v2);

	return v1;
}

Vector2D& operator/=(Vector2D& v1, Vector2D& v2)
{
	v2.Invert();

	v1 = Vector2DMultiply(v1, v2);

	return v1;
}