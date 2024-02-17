#include "Matrix4x4.h"

Matrix4x4::Matrix4x4(bool identity)
{
	switch (identity)
	{
	case false:
		lines = { Vector4D(), Vector4D(), Vector4D(), Vector4D() };

		elements = {
			0.f, 0.f, 0.f, 0.f,
			0.f, 0.f, 0.f, 0.f,
			0.f, 0.f, 0.f, 0.f,
			0.f, 0.f, 0.f, 0.f
		};
		break;

	case true:
		lines = { Vector4D(1.f, 0.f, 0.f, 0.f), Vector4D(0.f, 1.f, 0.f, 0.f), Vector4D(0.f, 0.f, 1.f, 0.f), Vector4D(0.f, 0.f, 0.f, 1.f) };

		elements = {
			1.f, 0.f, 0.f, 0.f,
			0.f, 1.f, 0.f, 0.f,
			0.f, 0.f, 1.f, 0.f,
			0.f, 0.f, 0.f, 1.f
		};
		break;
	}

	diagonal = Vector4D(elements[0], elements[5], elements[10], elements[15]);
}

Matrix4x4::Matrix4x4(Vector4D firstLine, Vector4D secondLine, Vector4D thirdLine, Vector4D fourthLine)
{
	lines.push_back(firstLine);
	lines.push_back(secondLine);
	lines.push_back(thirdLine);
	lines.push_back(fourthLine);

	for (int i = 0; i < 3; i++)
	{
		elements.push_back(lines[i].x);
		elements.push_back(lines[i].y);
		elements.push_back(lines[i].z);
		elements.push_back(lines[i].w);
	}

	diagonal = Vector4D(elements[0], elements[5], elements[10], elements[15]);
}

Matrix4x4::Matrix4x4(std::vector<float> _elements)
{
	if (_elements.size() > 16)
		abort();

	elements = _elements;

	for (int i = 0; i < 16; i += 4)
	{
		Vector4D line;

		line.x = elements[i];
		line.y = elements[i + 1];
		line.z = elements[i + 2];
		line.w = elements[i + 3];

		lines.push_back(line);
	}

	diagonal = Vector4D(elements[0], elements[5], elements[10], elements[15]);
}

void Matrix4x4::Print()
{
	std::cout << "Matrix 4x4 : " << std::endl;

	for (int i = 0; i < lines.size(); i++)
	{
		lines[i].BlankPrint();
	}

	std::cout << std::endl;
}

Vector4D Matrix4x4::Diagonal()
{
	return diagonal;
}

float Matrix4x4::Trace()
{
	return diagonal.x + diagonal.y + diagonal.z + diagonal.w;
}

float Matrix4x4::operator[](int index)
{
	if (index < 0 || index > 15)
	{
		std::cout << "Error : overflow" << std::endl;
		return NULL;
	}

	return elements[index];
}

Matrix4x4 Matrix3x3Homogeneous(Matrix3x3 m)
{
	return Matrix4x4({
		m[0], m[1], m[2], 0.f,
		m[3], m[4], m[5], 0.f,
		m[6], m[7], m[8], 0.f,
		0.f, 0.f, 0.f, 1.f
		});
}

Matrix4x4 Matrix4x4Opposite(Matrix4x4 mat)
{
	std::vector<float> newElements;
	newElements.resize(mat.elements.size());

	for (int i = 0; i < mat.elements.size(); i++)
	{
		newElements[i] = -1 * mat[i];
	}

	return Matrix4x4(newElements);
}

Matrix4x4 Matrix4x4Transpose(Matrix4x4 mat)
{
	return Matrix4x4({
		mat[0], mat[4], mat[8], mat[12],
		mat[1], mat[5], mat[9], mat[13],
		mat[2], mat[6], mat[10], mat[14],
		mat[3], mat[7], mat[11], mat[15]
		});
}

Matrix4x4 Matrix4x4Add(Matrix4x4 mat1, Matrix4x4 mat2)
{
	std::vector<float> newElements;
	newElements.resize(mat1.elements.size());

	for (int i = 0; i < 16; i++)
	{
		newElements[i] = mat1[i] + mat2[i];
	}

	return Matrix4x4(newElements);
}

Matrix4x4 Matrix4x4MultiplyNumber(Matrix4x4 mat, float number)
{
	std::vector<float> newElements;
	newElements.resize(mat.elements.size());

	for (int i = 0; i < 16; i++)
	{
		newElements[i] = mat[i] * number;
	}

	return Matrix4x4(newElements);
}

Matrix4x4 Matrix4x4Multiply(Matrix4x4 mat1, Matrix4x4 mat2)
{
	std::vector<float> newElements;
	newElements.resize(mat1.elements.size());

	newElements[0] = mat1[0] * mat2[0] + mat1[1] * mat2[4] + mat1[2] * mat2[8] + mat1[3] * mat2[12];
	newElements[1] = mat1[0] * mat2[1] + mat1[1] * mat2[5] + mat1[2] * mat2[9] + mat1[3] * mat2[13];
	newElements[2] = mat1[0] * mat2[2] + mat1[1] * mat2[6] + mat1[2] * mat2[10] + mat1[3] * mat2[14];
	newElements[3] = mat1[0] * mat2[3] + mat1[1] * mat2[7] + mat1[2] * mat2[11] + mat1[3] * mat2[15];
	newElements[4] = mat1[4] * mat2[0] + mat1[5] * mat2[4] + mat1[6] * mat2[8] + mat1[7] * mat2[12];
	newElements[5] = mat1[4] * mat2[1] + mat1[5] * mat2[5] + mat1[6] * mat2[9] + mat1[7] * mat2[13];
	newElements[6] = mat1[4] * mat2[2] + mat1[5] * mat2[6] + mat1[6] * mat2[10] + mat1[7] * mat2[14];
	newElements[7] = mat1[4] * mat2[3] + mat1[5] * mat2[7] + mat1[6] * mat2[11] + mat1[7] * mat2[15];
	newElements[8] = mat1[8] * mat2[0] + mat1[9] * mat2[4] + mat1[10] * mat2[8] + mat1[11] * mat2[12];
	newElements[9] = mat1[8] * mat2[1] + mat1[9] * mat2[5] + mat1[10] * mat2[9] + mat1[11] * mat2[13];
	newElements[10] = mat1[8] * mat2[2] + mat1[9] * mat2[6] + mat1[10] * mat2[10] + mat1[11] * mat2[14];
	newElements[11] = mat1[8] * mat2[3] + mat1[9] * mat2[7] + mat1[10] * mat2[11] + mat1[11] * mat2[15];
	newElements[12] = mat1[12] * mat2[0] + mat1[13] * mat2[4] + mat1[14] * mat2[8] + mat1[15] * mat2[12];
	newElements[13] = mat1[12] * mat2[1] + mat1[13] * mat2[5] + mat1[14] * mat2[9] + mat1[15] * mat2[13];
	newElements[14] = mat1[12] * mat2[2] + mat1[13] * mat2[6] + mat1[14] * mat2[10] + mat1[15] * mat2[14];
	newElements[15] = mat1[12] * mat2[3] + mat1[13] * mat2[7] + mat1[14] * mat2[11] + mat1[15] * mat2[15];

	return Matrix4x4(newElements);
}

float Matrix4x4Determinant(Matrix4x4 mat)
{
	float det;

	Matrix3x3 m1({
		mat[5], mat[6], mat[7],
		mat[9], mat[10], mat[11],
		mat[13], mat[14], mat[15]
		});

	Matrix3x3 m2({
		mat[1], mat[2], mat[3],
		mat[9], mat[10], mat[11],
		mat[13], mat[14], mat[15]
		});

	Matrix3x3 m3({
			mat[1], mat[2], mat[3],
			mat[5], mat[6], mat[7],
			mat[13], mat[14], mat[15]
		});

	Matrix3x3 m4({
			mat[1], mat[2], mat[3],
			mat[5], mat[6], mat[7],
			mat[9], mat[10], mat[11]
		});

	det = (mat[0] * Matrix3x3Determinant(m1)) - (mat[4] * Matrix3x3Determinant(m2)) + (mat[8] * Matrix3x3Determinant(m3)) - (mat[12] * Matrix3x3Determinant(m4));

	return det;
}

Matrix4x4 Matrix4x4TRS(float x, float y, float z, float thetaX, float thetaY, float thetaZ, float sX, float sY, float sZ)
{
	Matrix4x4 translate({
		1.f, 0.f, 0.f, x,
		0.f, 1.f, 0.f, y,
		0.f, 0.f, 1.f, z,
		0.f, 0.f, 0.f, 1.f
		});

	Matrix4x4 rotate = Matrix3x3Homogeneous(Matrix3x3Rotation(thetaX, thetaY, thetaZ));

	Matrix4x4 scale({
		sX, 0.f, 0.f, 0.f,
		0.f, sY, 0.f, 0.f,
		0.f, 0.f, sZ, 0.f,
		0.f, 0.f, 0.f, 1.f
		});

	Matrix4x4 TRS = translate * (rotate * scale);

	return TRS;
}

Matrix4x4 operator+(const Matrix4x4& mat1, const Matrix4x4& mat2)
{
	Matrix4x4 m;

	m = Matrix4x4Add(mat1, mat2);

	return m;
}

Matrix4x4 operator*(const Matrix4x4& mat1, const Matrix4x4& mat2)
{
	Matrix4x4 m;

	m = Matrix4x4Multiply(mat1, mat2);

	return m;
}

Vector4D operator*(Matrix4x4& m, const Vector4D& v)
{
	Vector4D vR;

	vR.x = (m[0] * v.x) + (m[1] * v.y) + (m[2] * v.z) + (m[3] * v.w);
	vR.y = (m[4] * v.x) + (m[5] * v.y) + (m[6] * v.z) + (m[7] * v.w);
	vR.z = (m[8] * v.x) + (m[9] * v.y) + (m[10] * v.z) + (m[11] * v.w);
	vR.w = (m[12] * v.x) + (m[13] * v.y) + (m[14] * v.z) + (m[15] * v.w);

	return vR;
}
