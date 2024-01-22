#include "Display.h"

Camera* Camera::instance = NULL;

Camera::Camera(int _width, int _height) 
{
    Init(_width, _height);
}

void Camera::Init(int _width, int _height)
{
    width = _width;
    height = _height;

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

void Display() {
    float time = glutGet(GLUT_ELAPSED_TIME);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    Camera* camera = Camera::GetInstance();
    gluLookAt(0, 0, 0, cosf(camera->yaw), 0, sinf(camera->yaw), 0, 1, 0);
    glTranslatef(0.f, 0.f, -4.f);
    glRotatef(time * 0.02f, 0, 1, 0.1);
    glRotatef(time * 0.03f, 0, 0, 1);
    glRotatef(time * 0.02f, 1, 0, 0.1);
    //glScalef(0.5f, 0.5f, 0.5f);

    //draw::drawTriangle();
    //draw::drawQuad();
    draw::drawCube(0.5f, 0.5f, 0.5f);
    //draw::drawCone(30);
    //draw::drawSphere(50, 50);
    //draw::drawPointSphere(100, 100);
    //draw::drawGizmo();

    glPopMatrix();

    glFlush();

}