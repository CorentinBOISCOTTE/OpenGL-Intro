#include "Util.h"

AmbientLight::AmbientLight()
{
    params = new GLfloat[4]{ 1.f, 0.f, 0.f, 1.f };
}

AmbientLight::~AmbientLight()
{
    delete[] params;
}

DirectionalLight::DirectionalLight()
{
    params = new GLfloat[4]{ 1.f, 1.f, 10.f, 1.f };
}

DirectionalLight::~DirectionalLight()
{
    delete[] params;
}

void timer(int value) 
{
    glutPostRedisplay();
    glutTimerFunc(25, timer, 0);
}

void Keyboard(unsigned char key, int x, int y)
{
    AmbientLight aLight;
    DirectionalLight dLight;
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
        camera->yaw += PI / 20.f;
        break;

    case 'm':
    case 'M':
        camera->yaw -= PI / 20.f;
        break;

    case 'l':
    case 'L':
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        glLightfv(GL_LIGHT0, GL_AMBIENT, aLight.params);
        glLightfv(GL_LIGHT0, GL_POSITION, dLight.params);
        glEnable(GL_COLOR_MATERIAL);
        break;

    case 'y':
    case 'Y':
        glDisable(GL_LIGHTING);
        glDisable(GL_COLOR_MATERIAL);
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