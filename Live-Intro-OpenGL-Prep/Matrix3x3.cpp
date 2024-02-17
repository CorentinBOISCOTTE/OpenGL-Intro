#include "Matrix3x3.h"

Matrix3x3::Matrix3x3(bool identity)
{
	switch (identity)
	{
	case false:
		lines = { Vector3D(), Vector3D(), Vector3D() };

		elements = {
			0.f, 0.f, 0.f,
			0.f, 0.f, 0.f,
			0.f, 0.f, 0.f
		};
		break;

	case true:
		lines = { Vector3D(1.f, 0.f, 0.f), Vector3D(0.f, 1.f, 0.f), Vector3D(0.f, 0.f, 1.f) };

		elements = {
			1.f, 0.f, 0.f,
			0.f, 1.f, 0.f,
			0.f, 0.f, 1.f
		};
		break;
	}

	diagonal = Vector3D(elements[0], elements[4], elements[8]);
}

Matrix3x3::Matrix3x3(Vector3D firstLine, Vector3D secondLine, Vector3D thirdLine)
{
	lines.push_back(firstLine);
	lines.push_back(secondLine);
	lines.push_back(thirdLine);

	for (int i = 0; i < 3; i++)
	{
		elements.push_back(lines[i].x);
		elements.push_back(lines[i].y);
		elements.push_back(lines[i].z);
	}

	diagonal = Vector3D(elements[0], elements[4], elements[8]);
}

Matrix3x3::Matrix3x3(std::vector<float> _elements)
{
	if (_elements.size() > 9)
		abort();

	elements = _elements;

	for (int i = 0; i < 9; i += 3)
	{
		Vector3D line;

		line.x = elements[i];
		line.y = elements[i + 1];
		line.z = elements[i + 2];

		lines.push_back(line);
	}

	diagonal = Vector3D(elements[0], elements[4], elements[8]);
}

void Matrix3x3::Print()
{
	std::cout << "Matrix 3x3 : " << std::endl;

	for (int i = 0; i < lines.size(); i++)
	{
		lines[i].BlankPrint();
	}

	std::cout << std::endl;
}

Vector3D Matrix3x3::Diagonal()
{
	return diagonal;
}

float Matrix3x3::Trace()
{
	return diagonal.x + diagonal.y + diagonal.z;
}

float Matrix3x3::operator[](int index)
{
	if (index < 0 || index > 8)
	{
		std::cout << "Error : overflow" << std::endl;
		return NULL;
	}

	return elements[index];
}

Matrix3x3 Matrix3x3Opposite(Matrix3x3 mat)
{
	std::vector<float> newElements;
	newElements.resize(mat.elements.size());

	for (int i = 0; i < mat.elements.size(); i++)
	{
		newElements[i] = -1 * mat[i];
	}

	return Matrix3x3(newElements);
}

Matrix3x3 Matrix3x3Transpose(Matrix3x3 mat)
{
	return Matrix3x3({
		mat[0], mat[3], mat[6],
		mat[1], mat[4], mat[7],
		mat[2], mat[5], mat[8]
		});
}

Matrix3x3 Matrix3x3Add(Matrix3x3 mat1, Matrix3x3 mat2)
{
	std::vector<float> newElements;
	newElements.resize(mat1.elements.size());

	for (int i = 0; i < 9; i++)
	{
		newElements[i] = mat1[i] + mat2[i];
	}

	return Matrix3x3(newElements);
}

Matrix3x3 Matrix3x3MultiplyNumber(Matrix3x3 mat, float number)
{
	std::vector<float> newElements;
	newElements.resize(mat.elements.size());

	for (int i = 0; i < 9; i++)
	{
		newElements[i] = mat[i] * number;
	}

	return Matrix3x3(newElements);
}

Matrix3x3 Matrix3x3Multiply(Matrix3x3 mat1, Matrix3x3 mat2)
{
	std::vector<float> newElements;
	newElements.resize(mat1.elements.size());

	newElements[0] = (mat1[0] * mat2[0]) + (mat1[1] * mat2[3]) + (mat1[2] * mat2[6]);
	newElements[1] = (mat1[0] * mat2[1]) + (mat1[1] * mat2[4]) + (mat1[2] * mat2[7]);
	newElements[2] = (mat1[0] * mat2[2]) + (mat1[1] * mat2[5]) + (mat1[2] * mat2[8]);
	newElements[3] = (mat1[3] * mat2[0]) + (mat1[4] * mat2[3]) + (mat1[5] * mat2[6]);
	newElements[4] = (mat1[3] * mat2[1]) + (mat1[4] * mat2[4]) + (mat1[5] * mat2[7]);
	newElements[5] = (mat1[3] * mat2[2]) + (mat1[4] * mat2[5]) + (mat1[5] * mat2[8]);
	newElements[6] = (mat1[6] * mat2[0]) + (mat1[7] * mat2[3]) + (mat1[8] * mat2[6]);
	newElements[7] = (mat1[6] * mat2[1]) + (mat1[7] * mat2[4]) + (mat1[8] * mat2[7]);
	newElements[8] = (mat1[6] * mat2[2]) + (mat1[7] * mat2[5]) + (mat1[8] * mat2[8]);

	return Matrix3x3(newElements);
}

float Matrix3x3Determinant(Matrix3x3 mat)
{
	float det;

	Matrix2x2 m1({
		mat[4], mat[5],
		mat[7], mat[8]
		});

	Matrix2x2 m2({
		mat[1], mat[2],
		mat[7], mat[8]
		});

	Matrix2x2 m3({
		mat[1], mat[2],
		mat[4], mat[5]
		});

	det = (mat[0] * Matrix2x2Determinant(m1)) - (mat[3] * Matrix2x2Determinant(m2)) + (mat[6] * Matrix2x2Determinant(m3));

	return det;
}

Matrix3x3 Matrix3x3Rotation(float thetaX, float thetaY, float thetaZ)
{
	return Matrix3x3RotationZ(thetaZ) * Matrix3x3RotationY(thetaY) * Matrix3x3RotationX(thetaX);
}

Matrix3x3 Matrix3x3RotationX(float thetaX)
{
	return Matrix3x3({
		1.f, 0.f, 0.f,
		0.f, cosf(thetaX), -sinf(thetaX),
		0.f, sinf(thetaX), cosf(thetaX)
		});
}

Matrix3x3 Matrix3x3RotationY(float thetaY)
{
	return Matrix3x3({
		cosf(thetaY), 0.f, sinf(thetaY),
		0.f, 1.f, 0.f,
		-sinf(thetaY), 0.f, cosf(thetaY)
		});
}

Matrix3x3 Matrix3x3RotationZ(float thetaZ)
{
	return Matrix3x3({
		cosf(thetaZ), -sinf(thetaZ), 0.f,
		sinf(thetaZ), cosf(thetaZ), 0.f,
		0.f, 0.f, 1.f
		});
}

Matrix3x3 operator+(const Matrix3x3& mat1, const Matrix3x3& mat2)
{
	Matrix3x3 m;

	m = Matrix3x3Add(mat1, mat2);

	return m;
}

Matrix3x3 operator*(const Matrix3x3& mat1, const Matrix3x3& mat2)
{
	Matrix3x3 m;

	m = Matrix3x3Multiply(mat1, mat2);

	return m;
}

Vector3D operator*(Matrix3x3& m, const Vector3D& v)
{
	Vector3D vR;

	vR.x = (m[0] * v.x) + (m[1] * v.y) + (m[2] * v.z);
	vR.y = (m[3] * v.x) + (m[4] * v.y) + (m[5] * v.z);
	vR.z = (m[6] * v.x) + (m[7] * v.y) + (m[8] * v.z);

	return vR;
}
