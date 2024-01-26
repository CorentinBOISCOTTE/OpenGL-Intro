#pragma once

#include <iostream>
#include "freeglut/GL/freeglut.h"
#include "Display.h"

void timer(int value);

void Keyboard(unsigned char key, int x, int y);
void SpecialKeyboard(int key, int x, int y);

class AmbientLight
{
public:
	GLfloat* params;

	AmbientLight();
	~AmbientLight();
};

class DirectionalLight
{
public:
	GLfloat* params;

	DirectionalLight();
	~DirectionalLight();
};