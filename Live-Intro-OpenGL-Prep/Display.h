#pragma once

#include <iostream>
#include "freeglut/GL/freeglut.h"
#include "src/draw.hpp"
#include "Textures.h"
#include "Util.h"
#include "Camera.h"
#include "Matrix4x4.h"

void InitTexures();
void Display();
void Display1(float time);
void Display2();
void Display3();
void Display4(float time);
void Display5();

class Object
{
public:
    Matrix4x4 TRS;

    Vector3D pos;

    Object(float x, float y, float z, float rX, float rY, float rZ, float sX, float sY, float sZ, Object* parent = nullptr);
    ~Object() = default;

    void DrawCube();
    void DrawSphere(int longitudeResolution, int latitudeResolution);
    void DrawCylinder();

};