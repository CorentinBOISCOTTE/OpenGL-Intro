#include "Vector3D.h"
#include "Matrix3x3.h"

Vector3D::Vector3D() : x(0.f), y(0.f), z(0.f) {}

Vector3D::Vector3D(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

Vector3D::Vector3D(float coords) : x(coords), y(coords), z(coords) {}

void Vector3D::Print()
{
	std::cout << "Vector3D : " << "x = " << x << ", y = " << y << ", z = " << z << std::endl;
}

void Vector3D::BlankPrint()
{
	std::cout << x << "  " << y << "  " << z << std::endl;
}

void Vector3D::Opposite()
{
	x *= -1.f;
	y *= -1.f;
	z *= -1.f;
}

void Vector3D::Invert()
{
	x = 1 / x;
	y = 1 / y;
	z = 1 / z;
}

void Vector3D::AddNumber(float number)
{
	x += number;
	y += number;
	z += number;
}

void Vector3D::MultiplyNumber(float number)
{
	x *= number;
	y *= number;
	z *= number;
}

float Vector3D::operator[](int index)
{
	if (index < 0 || index > 2)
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
}

Vector3D Vector3DAdd(Vector3D v1, Vector3D v2)
{
	Vector3D v;

	v.x = v1.x + v2.x;
	v.y = v1.y + v2.y;
	v.z = v1.z + v2.z;

	return v;
}

Vector3D Vector3DMultiply(Vector3D v1, Vector3D v2)
{
	Vector3D v;

	v.x = v1.x * v2.x;
	v.y = v1.y * v2.y;
	v.z = v1.z * v2.z;

	return v;
}

Vector3D Vector3DMidPoint(Vector3D v1, Vector3D v2)
{
	Vector3D v3;

	v3.x = (v1.x + v2.x) / 2;
	v3.y = (v1.y + v2.y) / 2;
	v3.z = (v1.z + v2.z) / 2;

	return v3;
}

float Vector3DDistance(Vector3D p1, Vector3D p2)
{
	float xSquared = powf(p1.x - p2.x, 2.f);
	float ySquared = powf(p1.y - p2.y, 2.f);
	float zSquared = powf(p1.z - p2.z, 2.f);
	float dist = sqrtf(xSquared + ySquared + zSquared);

	return dist;
}

float Vector3DSquaredNorm(Vector3D v)
{
	float xSquared = powf(v.x, 2.f);
	float ySquared = powf(v.y, 2.f);
	float zSquared = powf(v.z, 2.f);
	float squaredNorm = xSquared + ySquared + zSquared;

	return squaredNorm;
}

float Vector3DNorm(Vector3D v)
{
	float norm = sqrtf(Vector3DSquaredNorm(v));

	return norm;
}

float Vector3DDotProduct(Vector3D v1, Vector3D v2)
{
	float dotProduct = (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);

	return dotProduct;
}

Vector3D Vector3DCrossProduct(Vector3D v1, Vector3D v2)
{
	Vector3D v3;

	v3.x = (v1.y * v2.z) - (v1.z * v2.y);
	v3.y = (v1.z * v2.x) - (v1.x * v2.z);
	v3.z = (v1.x * v2.y) - (v1.y * v2.x);

	return v3;
}

float Vector3DGetAngle(Vector3D v1, Vector3D v2)
{
	float dotProduct = Vector3DDotProduct(v1, v2);
	float v1Norm = Vector3DNorm(v1);
	float v2Norm = Vector3DNorm(v2);

	if ((v1Norm * v2Norm) <= 0.0f)
		return 0.0f;

	float angle = acosf(dotProduct / (v1Norm * v2Norm));

	return angle;
}

Vector3D Vector3DRotate(Vector3D p, float thetaX, float thetaY, float thetaZ)
{
	Matrix3x3 rotate = Matrix3x3Rotation(thetaX, thetaY, thetaZ);

	Vector3D v = rotate * p;

	return v;
}

Vector3D operator+(const Vector3D& v1, const Vector3D& v2)
{
	Vector3D v;

	v = Vector3DAdd(v1, v2);

	return v;
}

Vector3D operator-(const Vector3D& v1, const Vector3D& v2)
{
	Vector3D v;
	Vector3D v3 = v2;

	v3.Opposite();
	v = Vector3DAdd(v1, v3);

	return v;
}

Vector3D operator*(const Vector3D& v1, const Vector3D& v2)
{
	Vector3D v;

	v = Vector3DMultiply(v1, v2);

	return v;
}

Vector3D operator/(const Vector3D& v1, const Vector3D& v2)
{
	Vector3D v;
	Vector3D v3 = v2;

	v3.Invert();
	v = Vector3DMultiply(v1, v3);

	return v;
}

Vector3D& operator+=(Vector3D& v1, Vector3D& v2)
{
	v1 = Vector3DAdd(v1, v2);

	return v1;
}

Vector3D& operator-=(Vector3D& v1, Vector3D& v2)
{
	v2.Opposite();

	v1 = Vector3DAdd(v1, v2);

	return v1;
}

Vector3D& operator*=(Vector3D& v1, Vector3D& v2)
{
	v1 = Vector3DMultiply(v1, v2);

	return v1;
}

Vector3D& operator/=(Vector3D& v1, Vector3D& v2)
{
	v2.Invert();

	v1 = Vector3DMultiply(v1, v2);

	return v1;
}