#include "Util.h"

void timer(int value) 
{
    glutPostRedisplay();
    glutTimerFunc(25, timer, 0);
}

void Keyboard(unsigned char key, int x, int y)
{
    Camera* camera = Camera::GetInstance();

    switch (key)
    {
    case 'o':
    case 'O':
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(-1.0, 1.0, -1.0 * 0.666, 1.0 * 0.666, 0.01, 100);
        break;

    case 'p':
    case 'P':
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, 1.5, 0.01, 100.0);
        break;

    case 'n':
    case 'N':
        camera->yaw += PI / 12.f;
        break;

    case 'm':
    case 'M':
        camera->yaw -= PI / 12.f;
        break;
    }
}

void SpecialKeyboard(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_LEFT:
        glTranslatef(-0.25, 0.0, 0.0);
        break;

    case GLUT_KEY_RIGHT:
        glTranslatef(0.25, 0.0, 0.0);
        break;

    case GLUT_KEY_UP:
        glTranslatef(0.0, 0.25, 0.0);
        break;

    case GLUT_KEY_DOWN:
        glTranslatef(0.0, -0.25, 0.0);
        break;
    }
}