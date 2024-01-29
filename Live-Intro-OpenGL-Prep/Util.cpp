#include "Util.h"

State state;

AmbientLight::AmbientLight()
{
    params = new GLfloat[4]{ 1.f, 0.f, 0.f, 1.f };
    pos = new float[4]{ 1.f, 2.f, -4.f, 1.f };
}

AmbientLight::~AmbientLight()
{
    delete[] params;
    delete[] pos;
}

DirectionalLight::DirectionalLight()
{
    params = new GLfloat[4]{ 1.f, 1.f, 1.f, 1.f };
    pos = new float[4]{ 0.f, 3.f, -4.f, 0.f };
}

DirectionalLight::~DirectionalLight()
{
    delete[] params;
    delete[] pos;
}

void timer(int value) 
{
    glutPostRedisplay();
    glutTimerFunc(25, timer, 0);
}

void Keyboard(unsigned char key, int x, int y)
{
    Camera* camera = Camera::GetInstance();
        AmbientLight aLight;
        DirectionalLight dLight;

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
        camera->yaw -= PI / 20.f;
        break;

    case 'm':
    case 'M':
        camera->yaw += PI / 20.f;
        break;

    case 'l':
    case 'L':

        // glPushMatrix();
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        glEnable(GL_LIGHT1);
        glLightfv(GL_LIGHT0, GL_AMBIENT, aLight.params);
        glLightfv(GL_LIGHT0, GL_POSITION, aLight.pos);
        // glLightfv(GL_LIGHT1, GL_DIFFUSE, dLight.params);
        // glLightfv(GL_LIGHT1, GL_POSITION, dLight.pos);
        glEnable(GL_COLOR_MATERIAL);
        break;

    case 'y':
    case 'Y':
        glDisable(GL_COLOR_MATERIAL);
        glDisable(GL_LIGHT0);
        glDisable(GL_LIGHT1);
        glDisable(GL_LIGHTING);
        break;
    }
}

void Keyboard1(unsigned char key, int x, int y)
{

}

void Keyboard2(unsigned char key, int x, int y)
{

}

void Keyboard3(unsigned char key, int x, int y)
{

}

void Keyboard4(unsigned char key, int x, int y)
{

}

void Keyboard5(unsigned char key, int x, int y)
{

}

void SpecialKeyboard(int key, int x, int y)
{
    /*switch (exerciseState)
    {
    case ExerciseState::EXO2:
        SpecialKeyboard1(key, x, y);
        break;

    case ExerciseState::EXO5:
        SpecialKeyboard2(key, x, y);
        break;
    }*/
}

void SpecialKeyboard1(int key, int x, int y)
{
    Camera* camera = Camera::GetInstance();
    switch (key)
    {
    case GLUT_KEY_LEFT:
        camera->x -= 0.25;
        break;

    case GLUT_KEY_RIGHT:
        camera->x += 0.25;
        break;

    case GLUT_KEY_UP:
        camera->y += 0.25;
        break;

    case GLUT_KEY_DOWN:
        camera->y -= 0.25;
        break;
    }
}

void SpecialKeyboard2(int key, int x, int y)
{
    Camera* camera = Camera::GetInstance();
    switch (key)
    {
    case GLUT_KEY_LEFT:
        camera->x -= 0.25;
        break;

    case GLUT_KEY_RIGHT:
        camera->x += 0.25;
        break;

    case GLUT_KEY_UP:
        camera->z -= 0.25;
        break;

    case GLUT_KEY_DOWN:
        camera->z += 0.25;
        break;
    }
}

State::State()
{
    exerciseState = ExerciseState::EXO1;
    oldState = ExerciseState::EXO1;
}
