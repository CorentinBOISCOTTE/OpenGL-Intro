#pragma once

#include <iostream>
#include "freeglut/GL/freeglut.h"
#include "src/draw.hpp"
#include "Textures.h"
#include "Util.h"
constexpr float PI = 3.14159265359;

class Camera
{
	static Camera* instance;

	
public:
	int width;
	int height;

	float yaw = (3.f * PI) / 2.f;
	static Camera* GetInstance();
	Camera() = default;
	Camera(int _width, int _height);
	void Init(int _width, int _height);
	~Camera();
};

void InitTexures();
void Display();