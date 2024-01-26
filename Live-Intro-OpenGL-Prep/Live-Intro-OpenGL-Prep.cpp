#include <iostream>
#include "freeglut/GL/freeglut.h"
#include "src/draw.hpp"
#include "Util.h"

float width;
float height;
GLuint texID;

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    Camera* camera = Camera::GetInstance();
    camera->Init(1080, 720);

    glutCreateWindow("My GLUT Window");
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
    GLfloat params[4] = { 1.f, 1.f, 1.f, 1.f };
    /*glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT7);
    glLightfv(GL_LIGHT7, GL_AMBIENT, params);*/
    InitTexures();
    BMP textBMP("resources/images/bmpFile.bmp");
    glClearColor(0.2f, 0.2f, 0.2f,1.f);
    //glutReshapeFunc(Reshape);
    glutDisplayFunc(&Display);
    glutTimerFunc(25, timer, 0);
    glutPostRedisplay();
    glutKeyboardFunc(&Keyboard);
    glutSpecialFunc(&SpecialKeyboard);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 1.5, 0.01, 100.0);
    glutMainLoop();

    return 0;
}

