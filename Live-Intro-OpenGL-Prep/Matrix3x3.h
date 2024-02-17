#pragma once

#include <vector>
#include <stdbool.h>
#include "Vector3D.h"
#include "Matrix2x2.h"

class Matrix3x3
{
public:
	std::vector<Vector3D> lines;
	std::vector<float> elements;

	Vector3D diagonal;

	Matrix3x3(bool identity = false);
	Matrix3x3(Vector3D firstLine, Vector3D secondLine, Vector3D thirdLine);
	Matrix3x3(std::vector<float> _elements);
	~Matrix3x3() = default;

	void Print();

	Vector3D Diagonal();
	float Trace();

	float operator[](int index);
};

Matrix3x3 Matrix3x3Opposite(Matrix3x3 mat);
Matrix3x3 Matrix3x3Transpose(Matrix3x3 mat);
Matrix3x3 Matrix3x3Add(Matrix3x3 mat1, Matrix3x3 mat2);
Matrix3x3 Matrix3x3MultiplyNumber(Matrix3x3 mat, float number);
Matrix3x3 Matrix3x3Multiply(Matrix3x3 mat1, Matrix3x3 mat2);
float Matrix3x3Determinant(Matrix3x3 mat);
Matrix3x3 Matrix3x3Rotation(float thetaX, float thetaY, float thetaZ);
Matrix3x3 Matrix3x3RotationX(float thetaX);
Matrix3x3 Matrix3x3RotationY(float thetaY);
Matrix3x3 Matrix3x3RotationZ(float thetaZ);

Matrix3x3 operator+(const Matrix3x3& mat1, const Matrix3x3& mat2);
Matrix3x3 operator*(const Matrix3x3& mat1, const Matrix3x3& mat2);
Vector3D operator*(Matrix3x3& m, const Vector3D& v);