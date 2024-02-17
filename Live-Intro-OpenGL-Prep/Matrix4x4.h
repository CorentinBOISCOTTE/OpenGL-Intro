#pragma once

#include <vector>
#include <stdbool.h>
#include "Matrix3x3.h"

class Matrix4x4
{
public:
	std::vector<Vector4D> lines;
	std::vector<float> elements;

	Vector4D diagonal;

	Matrix4x4(bool identity = false);
	Matrix4x4(Vector4D firstLine, Vector4D secondLine, Vector4D thirdLine, Vector4D fourthLine);
	Matrix4x4(std::vector<float> _elements);
	~Matrix4x4() = default;

	void Print();

	Vector4D Diagonal();
	float Trace();

	float operator[](int index);
};

Matrix4x4 Matrix3x3Homogeneous(Matrix3x3 m);
Matrix4x4 Matrix4x4Opposite(Matrix4x4 mat);
Matrix4x4 Matrix4x4Transpose(Matrix4x4 mat);
Matrix4x4 Matrix4x4Add(Matrix4x4 mat1, Matrix4x4 mat2);
Matrix4x4 Matrix4x4MultiplyNumber(Matrix4x4 mat, float number);
Matrix4x4 Matrix4x4Multiply(Matrix4x4 mat1, Matrix4x4 mat2);
float Matrix4x4Determinant(Matrix4x4 mat);
Matrix4x4 Matrix4x4TRS(float x, float y, float z, float thetaX, float thetaY, float thetaZ, float sX, float sY, float sZ);

Matrix4x4 operator+(const Matrix4x4& mat1, const Matrix4x4& mat2);
Matrix4x4 operator*(const Matrix4x4& mat1, const Matrix4x4& mat2);
Vector4D operator*(Matrix4x4& m, const Vector4D& v);