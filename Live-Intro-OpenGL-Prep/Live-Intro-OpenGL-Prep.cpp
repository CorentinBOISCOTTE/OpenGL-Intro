#include <iostream>
#include "freeglut/GL/freeglut.h"
#include "src/draw.hpp"
#include "Display.h"
#include "Util.h"
#include <string>
#include <fstream>
#include <sstream>
float width;
float height;

int main(int argc, char *argv[])
{
    std::ifstream file("resources/images/ppmFile.ppm");
    std::string line;
    while (std::getline(file, line))
    {
        std::string value;
        std::istringstream ss(line);
        while (ss >> value)
        {
            if (value == "#")
                break;
            std::cout << value << " ";
        }
        std::cout << std::endl;
    }
    glutInit(&argc, argv);
    Camera* camera = Camera::GetInstance();
    camera->Init(1080, 720);

    glutCreateWindow("My GLUT Window");
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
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

