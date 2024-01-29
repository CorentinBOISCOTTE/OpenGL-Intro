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
    switch (key)
    {
    case '1':
        state.oldState = state.exerciseState;
        state.exerciseState = ExerciseState::EXO1;
        camera->x = 0.f;
        camera->y = 0.f;
        camera->z = 4.f;
        camera->yaw = (3.f * PI) / 2.f;;
        break;

    case '2':
        state.oldState = state.exerciseState;
        state.exerciseState = ExerciseState::EXO2;
        camera->x = 0.f;
        camera->y = 0.f;
        camera->z = 4.f;
        camera->yaw = (3.f * PI) / 2.f;;
        break;

    case '3':
        state.oldState = state.exerciseState;
        state.exerciseState = ExerciseState::EXO3;
        camera->x = 0.f;
        camera->y = 0.f;
        camera->z = 4.f;
        camera->yaw = (3.f * PI) / 2.f;;
        break;

    case '4':
        state.oldState = state.exerciseState;
        state.exerciseState = ExerciseState::EXO4;
        camera->x = 0.f;
        camera->y = 0.f;
        camera->z = 4.f;
        camera->yaw = (3.f * PI) / 2.f;;
        break;

    case '5':
        state.oldState = state.exerciseState;
        state.exerciseState = ExerciseState::EXO5;
        camera->x = 0.f;
        camera->y = 0.f;
        camera->z = 4.f;
        camera->yaw = (3.f * PI) / 2.f;;
        break;
    }

    switch (state.exerciseState)
    {
    case ExerciseState::EXO1:
        break;

    case ExerciseState::EXO2:
        Keyboard2(key, x, y);
        break;

    case ExerciseState::EXO3:
        break;

    case ExerciseState::EXO4:
        break;

    case ExerciseState::EXO5:
        Keyboard5(key, x, y);
        break;
    }
}

void Keyboard2(unsigned char key, int x, int y)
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
        camera->yaw += PI / 20.f;
        break;

    case 'm':
    case 'M':
        camera->yaw -= PI / 20.f;
        break;
    }
}

void Keyboard5(unsigned char key, int x, int y)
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
        camera->yaw -= PI / 20.f;
        break;

    case 'm':
    case 'M':
        camera->yaw += PI / 20.f;
        break;
    }
}

void SpecialKeyboard(int key, int x, int y)
{
    switch (state.exerciseState)
    {
    case ExerciseState::EXO2:
        SpecialKeyboard1(key, x, y);
        break;

    case ExerciseState::EXO5:
        SpecialKeyboard2(key, x, y);
        break;
    }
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

ExerciseState GetState()
{
    return state.exerciseState;
}

ExerciseState GetOldState()
{
    return state.oldState;
}