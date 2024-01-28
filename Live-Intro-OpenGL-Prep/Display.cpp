#include "Display.h"

PPM texturePPM("resources/images/snail.ppm");

void InitTexures()
{
    glGenTextures(1, &texturePPM.texID);

    glBindTexture(GL_TEXTURE_2D, texturePPM.texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texturePPM.width, texturePPM.height, 0, GL_RGB, GL_UNSIGNED_BYTE, texturePPM.pixelData.data());
}

Camera* Camera::instance = nullptr;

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
    /*glRotatef(time * 0.02f, 0, 1, 0.1);
    glRotatef(time * 0.03f, 0, 0, 1);
    glRotatef(time * 0.02f, 1, 0, 0.1);*/
    //glScalef(0.5f, 0.5f, 0.5f);

    //draw::drawTriangle();
    //draw::drawQuad();
    //draw::drawCube(0.5f, 0.5f, 0.5f);
    //draw::drawCone(30);
    //draw::drawSphere(50, 50);
    //draw::drawPointSphere(100, 100);
    //draw::drawGizmo();

    //glBindTexture(GL_TEXTURE_2D, texturePPM.texID);
    //draw::DrawQuadPPM();

    //glBindTexture(GL_TEXTURE_2D, texID);

    //draw::DrawCubeLight(0.5f, 0.5f, 0.5f);

    draw::DrawCubePerso(-0.5f, -0.5f, 0.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, 0.f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -0.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -1.f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -1.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -2.f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -2.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -3.f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -3.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -4.f, 1.f);
    draw::DrawCubePerso(-1.f, -0.5f, -4.f, 1.f);
    draw::DrawCubePerso(-1.5f, -0.5f, -4.f, 1.f);
    draw::DrawCubePerso(-2.f, -0.5f, -4.f, 1.f);
    /*DirectionalLight dLight;
    AmbientLight aLight;
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, aLight.params);
    glLightfv(GL_LIGHT0, GL_POSITION, dLight.params);
    glEnable(GL_COLOR_MATERIAL);*/


    glPopMatrix();

    glFlush();

}
