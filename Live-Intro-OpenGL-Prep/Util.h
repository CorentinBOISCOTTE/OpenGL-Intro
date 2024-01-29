#pragma once

#include <iostream>
#include "freeglut/GL/freeglut.h"
#include "Camera.h"

void timer(int value);

void Keyboard(unsigned char key, int x, int y);
void Keyboard1(unsigned char key, int x, int y);
void Keyboard2(unsigned char key, int x, int y);
void Keyboard3(unsigned char key, int x, int y);
void Keyboard4(unsigned char key, int x, int y);
void Keyboard5(unsigned char key, int x, int y);
void SpecialKeyboard(int key, int x, int y);
void SpecialKeyboard1(int key, int x, int y);
void SpecialKeyboard2(int key, int x, int y);

class AmbientLight
{
public:
	GLfloat* params;
	GLfloat* pos;

	AmbientLight();
	~AmbientLight();
};

class DirectionalLight
{
public:
	GLfloat* params;
	GLfloat* pos;

	DirectionalLight();
	~DirectionalLight();
};

enum class ExerciseState : int
{
	EXO1,
	EXO2,
	EXO3,
	EXO4,
	EXO5
};

class State
{
public:
	ExerciseState exerciseState;
	ExerciseState oldState;

	State();
	~State() = default;
};