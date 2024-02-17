#include "Matrix2x2.h"

Matrix2x2::Matrix2x2(bool identity)
{
	switch (identity)
	{
	case false:
		lines = { Vector2D(), Vector2D() };

		elements = {
			0.f, 0.f ,
			0.f, 0.f
		};

		diagonal = Vector2D(elements[0], elements[3]);
		break;

	case true:
		lines = { Vector2D(1.f, 0.f), Vector2D(0.f, 1.f) };

		elements = {
			1.f, 0.f ,
			0.f, 1.f
		};

		diagonal = Vector2D(elements[0], elements[3]);
		break;
	}
}

Matrix2x2::Matrix2x2(Vector2D firstLine, Vector2D secondLine)
{
	lines.push_back(firstLine);
	lines.push_back(secondLine);

	for (int i = 0; i < 2; i++)
	{
		elements.push_back(lines[i].x);
		elements.push_back(lines[i].y);
	}

	diagonal = Vector2D(elements[0], elements[3]);
}

Matrix2x2::Matrix2x2(std::vector<float> _elements)
{
	if (_elements.size() > 4)
		abort();

	elements = _elements;

	for (int i = 0; i < 4; i += 2)
	{
		Vector2D line;

		line.x = elements[i];
		line.y = elements[i + 1];

		lines.push_back(line);
	}

	diagonal = Vector2D(elements[0], elements[3]);
}

void Matrix2x2::Print()
{
	std::cout << "Matrix 2x2 : " << std::endl;

	for (int i = 0; i < lines.size(); i++)
	{
		lines[i].BlankPrint();
	}

	std::cout << std::endl;
}

Vector2D Matrix2x2::Diagonal()
{
	return diagonal;
}

float Matrix2x2::Trace()
{
	return diagonal.x + diagonal.y;
}

float Matrix2x2::operator[](int index)
{
	if (index < 0 || index > 3)
	{
		std::cout << "Error : overflow" << std::endl;
		return NULL;
	}

	return elements[index];
}

Matrix2x2 Matrix2x2Opposite(Matrix2x2 mat)
{
	std::vector<float> newElements;
	newElements.resize(mat.elements.size());

	for (int i = 0; i < mat.elements.size(); i++)
	{
		newElements[i] = -1 * mat[i];
	}

	return Matrix2x2(newElements);
}

Matrix2x2 Matrix2x2Transpose(Matrix2x2 mat)
{
	Matrix2x2 m({
		mat[0], mat[3],
		mat[2], mat[1]
		});

	return Matrix2x2(m);
}

Matrix2x2 Matrix2x2Add(Matrix2x2 mat1, Matrix2x2 mat2)
{
	std::vector<float> newElements;
	newElements.resize(mat1.elements.size());

	for (int i = 0; i < 4; i++)
	{
		newElements[i] = mat1[i] + mat2[i];
	}

	return Matrix2x2(newElements);
}

Matrix2x2 Matrix2x2MultiplyNumber(Matrix2x2 mat, float number)
{
	std::vector<float> newElements;
	newElements.resize(mat.elements.size());

	for (int i = 0; i < 4; i++)
	{
		newElements[i] = mat[i] * number;
	}

	return Matrix2x2(newElements);
}

Matrix2x2 Matrix2x2Multiply(Matrix2x2 mat1, Matrix2x2 mat2)
{
	std::vector<float> newElements;
	newElements.resize(mat1.elements.size());

	newElements[0] = (mat1[0] * mat2[0]) + (mat1[1] * mat2[2]);
	newElements[1] = (mat1[0] * mat2[1]) + (mat1[1] * mat2[3]);
	newElements[2] = (mat1[2] * mat2[0]) + (mat1[3] * mat2[2]);
	newElements[3] = (mat1[2] * mat2[1]) + (mat1[3] * mat2[3]);

	return Matrix2x2(newElements);
}

float Matrix2x2Determinant(Matrix2x2 mat)
{
	return (mat[0] * mat[3]) - (mat[1] * mat[2]);
}

Matrix2x2 Matrix2x2Rotation(float theta)
{
	return Matrix2x2({
		cosf(theta), -sinf(theta),
		sinf(theta), cosf(theta)
		});
}

Matrix2x2 operator+(const Matrix2x2& mat1, const Matrix2x2& mat2)
{
	Matrix2x2 m;

	m = Matrix2x2Add(mat1, mat2);

	return m;
}

Matrix2x2 operator*(const Matrix2x2& mat1, const Matrix2x2& mat2)
{
	Matrix2x2 m;

	m = Matrix2x2Multiply(mat1, mat2);

	return m;
}

Vector2D operator*(Matrix2x2& m, const Vector2D& v)
{
	Vector2D vR;

	vR.x = (m[0] * v.x) * (m[1] * v.y);
	vR.x = (m[2] * v.x) * (m[3] * v.y);

	return vR;
}

Matrix2x2Augmented::Matrix2x2Augmented(Matrix2x2 baseMatrix, Matrix2x2 secondMatrix)
{
	elements.push_back(baseMatrix[0]);
	elements.push_back(baseMatrix[1]);
	elements.push_back(secondMatrix[0]);
	elements.push_back(secondMatrix[1]);
	elements.push_back(baseMatrix[2]);
	elements.push_back(baseMatrix[3]);
	elements.push_back(secondMatrix[2]);
	elements.push_back(secondMatrix[3]);

	lines.resize(2);
	lines[0] = { baseMatrix.lines[0].x, baseMatrix.lines[0].y, secondMatrix.lines[0].x, secondMatrix.lines[0].y };
	lines[1] = { baseMatrix.lines[1].x, baseMatrix.lines[1].y, secondMatrix.lines[1].x, secondMatrix.lines[1].y };
}

void Matrix2x2Augmented::Print()
{
	std::cout << "Matrix 2x2 augmented : " << std::endl;

	for (int i = 0; i < lines.size(); i++)
	{
		lines[i].BlankPrint();
	}

	std::cout << std::endl;
}

float Matrix2x2Augmented::operator[](int index)
{
	if (index < 0 || index > 8)
	{
		std::cout << "Error : overflow" << std::endl;
		return NULL;
	}

	return elements[index];
}

