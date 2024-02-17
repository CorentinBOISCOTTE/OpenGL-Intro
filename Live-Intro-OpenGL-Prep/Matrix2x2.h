#pragma once

#include <vector>
#include <stdbool.h>
#include "Vector2D.h"
#include "Vector4D.h"

class Matrix2x2
{
public:
	std::vector<Vector2D> lines;
	std::vector<float> elements;

	Vector2D diagonal;

	Matrix2x2(bool identity = false);
	Matrix2x2(Vector2D firstLine, Vector2D secondLine);
	Matrix2x2(std::vector<float> _elements);
	~Matrix2x2() = default;

	void Print();

	Vector2D Diagonal();
	float Trace();

	float operator[](int index);
};

class Matrix2x2Augmented
{
public:
	std::vector<Vector4D> lines;
	std::vector<float> elements;

	Matrix2x2Augmented() = default;
	Matrix2x2Augmented(Matrix2x2 baseMatrix, Matrix2x2 secondMatrix = Matrix2x2(true));
	~Matrix2x2Augmented() = default;

	void Print();

	float operator[](int index);
};

Matrix2x2 Matrix2x2Opposite(Matrix2x2 mat);
Matrix2x2 Matrix2x2Transpose(Matrix2x2 mat);
Matrix2x2 Matrix2x2Add(Matrix2x2 mat1, Matrix2x2 mat2);
Matrix2x2 Matrix2x2MultiplyNumber(Matrix2x2 mat, float number);
Matrix2x2 Matrix2x2Multiply(Matrix2x2 mat1, Matrix2x2 mat2);
float Matrix2x2Determinant(Matrix2x2 mat);
Matrix2x2 Matrix2x2Rotation(float theta);

Matrix2x2 operator+(const Matrix2x2& mat1, const Matrix2x2& mat2);
Matrix2x2 operator*(const Matrix2x2& mat1, const Matrix2x2& mat2);
Vector2D operator*(const Matrix2x2& m, const Vector2D& v);