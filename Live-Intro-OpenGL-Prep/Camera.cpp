#include "Camera.h"

Camera* Camera::instance = nullptr;

Camera::Camera(int _width, int _height)
{
    Init(_width, _height);
}

void Camera::Init(int _width, int _height)
{
    width = _width;
    height = _height;

    x = 0.f;
    y = 0.f;
    z = 4.f;

    glutInitDisplayMode(GLUT_RGBA);
    glutInitWindowSize(width, height);
    glutInitWindowPosition(760, 360);

    glViewport(0, 0, width, height);
}

Camera::~Camera()
{
    delete instance;
}


Camera* Camera::GetInstance()
{
    if (instance == nullptr)
        instance = new Camera();

    return instance;
}