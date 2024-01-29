#pragma once

#include <iostream>
#include "freeglut/GL/freeglut.h"
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <stdbool.h>
#include <algorithm>

class PPM
{
public:
	std::vector<std::string> lines;
	std::vector<GLubyte> pixelData;

	std::string type;
	int width;
	int height;
	int maxValue;

	GLuint texID;

	PPM(std::string _path);
	~PPM() = default;
private:
	std::string path;

	void LoadTexture();
	void FillVectors();
};

class BMP
{
public:
	std::vector<GLubyte> pixelData;

	int width;
	int height;

	GLuint texID;

	BMP(std::string _path);
	~BMP() = default;

private:
	std::string path;

	void LoadBMP();
};