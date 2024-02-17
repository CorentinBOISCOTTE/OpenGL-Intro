#include "Vector4D.h"

Vector4D::Vector4D() : x(0.f), y(0.f), z(0.f), w(0.f) {}

Vector4D::Vector4D(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}

Vector4D::Vector4D(float coords) : x(coords), y(coords), z(coords), w(coords) {}

void Vector4D::Print()
{
	std::cout << "Vector4D : " << "x = " << x << ", y = " << y << ", z = " << z << ", w = " << w << std::endl;
}

void Vector4D::BlankPrint()
{
	std::cout << x << "  " << y << "  " << z << "  " << w << std::endl;
}

void Vector4D::Opposite()
{
	x *= -1.f;
	y *= -1.f;
	z *= -1.f;
	w *= -1.f;
}

void Vector4D::Invert()
{
	x = 1 / x;
	y = 1 / y;
	z = 1 / z;
	w = 1 / w;
}

void Vector4D::AddNumber(float number)
{
	x += number;
	y += number;
	z += number;
	w += number;
}

void Vector4D::MultiplyNumber(float number)
{
	x *= number;
	y *= number;
	z *= number;
	w *= number;
}

float Vector4D::operator[](int index)
{
	if (index < 0 || index > 3)
	{
		std::cout << "Error : overflow" << std::endl;
		return NULL;
	}

	if (index == 0)
		return x;
	else if (index == 1)
		return y;
	else if (index == 2)
		return z;
	else if (index == 3)
		return w;
}

Vector4D Vector3DHomogeneous(Vector3D v)
{
	return Vector4D(v.x, v.y, v.z, 1.f);
}

Vector4D Vector4DAdd(Vector4D v1, Vector4D v2)
{
	Vector4D v;

	v.x = v1.x + v2.x;
	v.y = v1.y + v2.y;
	v.z = v1.z + v2.z;
	v.w = v1.w + v2.w;

	return v;
}

Vector4D Vector4DMultiply(Vector4D v1, Vector4D v2)
{
	Vector4D v;

	v.x = v1.x * v2.x;
	v.y = v1.y * v2.y;
	v.z = v1.z * v2.z;
	v.w = v1.w * v2.w;

	return v;
}

Vector4D Vector4DMidPoint(Vector4D v1, Vector4D v2)
{
	Vector4D v3;

	v3.x = (v1.x + v2.x) / 2;
	v3.y = (v1.y + v2.y) / 2;
	v3.z = (v1.z + v2.z) / 2;
	v3.w = (v1.w + v2.w) / 2;

	return v3;
}

float Vector4DDistance(Vector4D p1, Vector4D p2)
{
	float xSquared = powf(p1.x - p2.x, 2.f);
	float ySquared = powf(p1.y - p2.y, 2.f);
	float zSquared = powf(p1.z - p2.z, 2.f);
	float wSquared = powf(p1.w - p2.w, 2.f);
	float dist = sqrtf(xSquared + ySquared + zSquared + wSquared);

	return dist;
}

float Vector4DSquaredNorm(Vector4D v)
{
	float xSquared = powf(v.x, 2.f);
	float ySquared = powf(v.y, 2.f);
	float zSquared = powf(v.z, 2.f);
	float wSquared = powf(v.w, 2.f);
	float squaredNorm = xSquared + ySquared + zSquared + wSquared;

	return squaredNorm;
}

float Vector4DNorm(Vector4D v)
{
	float norm = sqrtf(Vector4DSquaredNorm(v));

	return norm;
}

float Vector4DDotProduct(Vector4D v1, Vector4D v2)
{
	float dotProduct = (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z) + (v1.w * v2.w);

	return dotProduct;
}

Vector4D operator+(const Vector4D& v1, const Vector4D& v2)
{
	Vector4D v;

	v = Vector4DAdd(v1, v2);

	return v;
}

Vector4D operator-(const Vector4D& v1, const Vector4D& v2)
{
	Vector4D v;
	Vector4D v3 = v2;

	v3.Opposite();
	v = Vector4DAdd(v1, v3);

	return v;
}

Vector4D operator*(const Vector4D& v1, const Vector4D& v2)
{
	Vector4D v;

	v = Vector4DMultiply(v1, v2);

	return v;
}

Vector4D operator/(const Vector4D& v1, const Vector4D& v2)
{
	Vector4D v;
	Vector4D v3 = v2;

	v3.Invert();
	v = Vector4DMultiply(v1, v3);

	return v;
}

Vector4D& operator+=(Vector4D& v1, Vector4D& v2)
{
	v1 = Vector4DAdd(v1, v2);

	return v1;
}

Vector4D& operator-=(Vector4D& v1, Vector4D& v2)
{
	v2.Opposite();

	v1 = Vector4DAdd(v1, v2);

	return v1;
}

Vector4D& operator*=(Vector4D& v1, Vector4D& v2)
{
	v1 = Vector4DMultiply(v1, v2);

	return v1;
}

Vector4D& operator/=(Vector4D& v1, Vector4D& v2)
{
	v2.Invert();

	v1 = Vector4DMultiply(v1, v2);

	return v1;
}