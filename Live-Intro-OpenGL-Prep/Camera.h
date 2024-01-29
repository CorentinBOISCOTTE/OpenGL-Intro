#pragma once

#include "freeglut/GL/freeglut.h"
constexpr float PI = 3.14159265359;

class Camera
{
	static Camera* instance;


public:
	int width;
	int height;

	float yaw = (3.f * PI) / 2.f;
	float x;
	float y;
	float z;
	static Camera* GetInstance();
	Camera() = default;
	Camera(int _width, int _height);
	void Init(int _width, int _height);
	~Camera();
};