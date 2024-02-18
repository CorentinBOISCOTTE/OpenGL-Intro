#include "Display.h"

PPM texturePPM("resources/images/snail.ppm");
BMP textBMP("resources/images/bmpFile.bmp");

ExerciseState exerciseState = ExerciseState::EXO1;
ExerciseState oldState = ExerciseState::EXO1;

void InitTexures()
{
    glGenTextures(1, &texturePPM.texID);

    glBindTexture(GL_TEXTURE_2D, texturePPM.texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texturePPM.width, texturePPM.height, 0, GL_RGB, GL_UNSIGNED_BYTE, texturePPM.pixelData.data());

    glGenTextures(1, &textBMP.texID);

    glBindTexture(GL_TEXTURE_2D, textBMP.texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, textBMP.width, textBMP.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, textBMP.pixelData.data());
}

void Display() {
    float time = glutGet(GLUT_ELAPSED_TIME);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

    switch (exerciseState)
    {
    case ExerciseState::EXO1:
        Display1(time);
        break;
    case ExerciseState::EXO2:
        Display2();
        break;
    case ExerciseState::EXO3:
        Display3();
        break;
    case ExerciseState::EXO4:
        Display4(time);
        break;
    case ExerciseState::EXO5:
        Display5();
        break;

    }

    //glTranslatef(0.f, 0.f, -4.f);

    //Object cube(0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.f, 1.f, 1.f);
    //cube.DrawCube();

    //glTranslatef(0.f, 0.f, -4.f);
    //draw::drawCube(0.5f, 0.5f, 0.5f);

    glPopMatrix();

    glFlush();

    exerciseState = GetState();
    oldState = GetOldState();
}

void Display1(float time)
{
    glDisable(GL_COLOR_MATERIAL);
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHTING);
    glTranslatef(0.f, 0.f, -10.f);
    glRotatef(time * 0.02f, 0, 1, 0.1);
    glRotatef(time * 0.03f, 0, 0, 1);
    glRotatef(time * 0.02f, 1, 0, 0.1);

    draw::drawGizmo();

    glTranslatef(2.f, 0.f, 0.f);
    draw::drawTriangle();
    glTranslatef(-4.f, 0.f, 0.f);
    draw::drawQuad();
    glTranslatef(0.f, 2.f, 0.f);
    Object cube(-2.f, -1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 1.f, 1.f);
    cube.DrawCube();
    Object sphere(0.f, 2.f, 0.f, 0.f, 0.f, 0.f, 1.f, 1.f, 1.f, &cube);
    sphere.DrawSphere(50, 50);
    //draw::drawCube(0.5f, 0.5f, 0.5f);
    glTranslatef(2.f, 0.f, 0.f);
    draw::drawCone(30);
    glTranslatef(2.f, 0.f, 0.f);
    //draw::drawSphere(50, 50);
    glTranslatef(-2.f, -4.f, 0.f);
    draw::drawPointSphere(100, 100);
}

void Display2()
{
    glDisable(GL_COLOR_MATERIAL);
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHTING);
    Camera* camera = Camera::GetInstance();
    gluLookAt(camera->x, camera->y, 0, cosf(camera->yaw + PI), 0, sinf(camera->yaw + PI), 0, -1, 0);
    glTranslatef(0.f, 0.f, 4.f);
    draw::drawSphere(50, 50);
}

void Display3()
{
    glDisable(GL_COLOR_MATERIAL);
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHTING);
    glTranslatef(0.f, 0.f, -4.f);
    glBindTexture(GL_TEXTURE_2D, texturePPM.texID);
    draw::DrawQuadPPM();
    glBindTexture(GL_TEXTURE_2D, textBMP.texID);
    draw::DrawQuadBMP();
}

void Display4(float time)
{
   
    AmbientLight aLight;
    DirectionalLight dLight;

    glPushMatrix();
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT0, GL_AMBIENT, aLight.params);
    glLightfv(GL_LIGHT0, GL_POSITION, aLight.pos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, dLight.params);
    glLightfv(GL_LIGHT1, GL_POSITION, dLight.pos);
    glEnable(GL_COLOR_MATERIAL);
    glPopMatrix();

    glTranslatef(0.f, 0.f, -4.f);
    glRotatef(time * 0.02f, 0, 1, 0.1);
    glRotatef(time * 0.03f, 0, 0, 1);
    glRotatef(time * 0.02f, 1, 0, 0.1);
    glBindTexture(GL_TEXTURE_2D, texturePPM.texID);
    draw::DrawCubePerso(-0.5f, -0.5f, 0.5f, 1.f);

    glDisable(GL_COLOR_MATERIAL);
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHTING);
}

void Display5()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

    float* ambP = new float[4]{ 1.f, 1.f, 1.f, 1.f };
    float* ambPos = new float[4]{ 1.f, 1.f, 1.f, 0.f };
    float* dirP = new float[4]{ 1.f, 1.f, 1.f, 1.f };
    float* dirPos = new float[4]{ 5.f, 0.f, 14.f, 0.f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambP);
    glLightfv(GL_LIGHT0, GL_POSITION, ambPos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, dirP);
    glLightfv(GL_LIGHT1, GL_POSITION, dirPos);

    Camera* camera = Camera::GetInstance();
    gluLookAt(camera->x, 0, camera->z, camera->x + cosf(camera->yaw), 0, camera->z + sinf(camera->yaw), 0, 1, 0);
    glBindTexture(GL_TEXTURE_2D, texturePPM.texID);
    draw::DrawCubePerso(-0.5f, -0.5f, 0.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -0.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -1.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -2.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -3.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -4.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -5.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -6.5f, 1.f);
    draw::DrawCubePerso(-0.5f, -0.5f, -8.5f, 1.f);
    draw::DrawCubePerso(-1.5f, -0.5f, -8.5f, 1.f);
    draw::DrawCubePerso(-2.5f, -0.5f, -8.5f, 1.f);
    draw::DrawCubePerso(-3.5f, -0.5f, -8.5f, 1.f);
    draw::DrawCubePerso(-3.5f, -0.5f, -7.5f, 1.f);

    draw::DrawCubePerso(-0.5f, -0.5f, -6.5f, 1.f);
    draw::DrawCubePerso(0.5f, -0.5f, -6.5f, 1.f);
    draw::DrawCubePerso(1.5f, -0.5f, -6.5f, 1.f);
    draw::DrawCubePerso(2.5f, -0.5f, -6.5f, 1.f);
    draw::DrawCubePerso(3.5f, -0.5f, -6.5f, 1.f);
    draw::DrawCubePerso(0.5f, -0.5f, -8.5f, 1.f);
    draw::DrawCubePerso(1.5f, -0.5f, -8.5f, 1.f);
    draw::DrawCubePerso(2.5f, -0.5f, -8.5f, 1.f);
    draw::DrawCubePerso(3.5f, -0.5f, -8.5f, 1.f);

    draw::DrawCubePerso(3.5f, -0.5f, -5.5f, 1.f);
    draw::DrawCubePerso(3.5f, -0.5f, -4.5f, 1.f);
    draw::DrawCubePerso(3.5f, -0.5f, -3.5f, 1.f);
    draw::DrawCubePerso(4.5f, -0.5f, -3.5f, 1.f);
    draw::DrawCubePerso(5.5f, -0.5f, -5.5f, 1.f);
    draw::DrawCubePerso(5.5f, -0.5f, -4.5f, 1.f);
    draw::DrawCubePerso(5.5f, -0.5f, -3.5f, 1.f);
    draw::DrawCubePerso(5.5f, -0.5f, -7.5f, 1.f);
    draw::DrawCubePerso(5.5f, -0.5f, -6.5f, 1.f);

    draw::DrawCubePerso(5.5f, -0.5f, -8.5f, 1.f);
    draw::DrawCubePerso(5.5f, -0.5f, -9.5f, 1.f);
    draw::DrawCubePerso(5.5f, -0.5f, -10.5f, 1.f);
    draw::DrawCubePerso(5.5f, -0.5f, -11.5f, 1.f);
    draw::DrawCubePerso(5.5f, -0.5f, -12.5f, 1.f);
    draw::DrawCubePerso(5.5f, -0.5f, -13.5f, 1.f);

    draw::DrawCubePerso(3.5f, -0.5f, -9.5f, 1.f);
    draw::DrawCubePerso(3.5f, -0.5f, -10.5f, 1.f);
    draw::DrawCubePerso(3.5f, -0.5f, -11.5f, 1.f);
    draw::DrawCubePerso(3.5f, -0.5f, -12.5f, 1.f);

    draw::DrawCubePerso(3.5f, -0.5f, -13.5f, 1.f);

    draw::DrawCubePerso(-2.5f, -0.5f, 0.5f, 1.f);
    draw::DrawCubePerso(-2.5f, -0.5f, -0.5f, 1.f);
    draw::DrawCubePerso(-2.5f, -0.5f, -1.5f, 1.f);
    draw::DrawCubePerso(-2.5f, -0.5f, -2.5f, 1.f);
    draw::DrawCubePerso(-2.5f, -0.5f, -3.5f, 1.f);
    draw::DrawCubePerso(-2.5f, -0.5f, -4.5f, 1.f);
    draw::DrawCubePerso(-2.5f, -0.5f, -5.5f, 1.f);
    draw::DrawCubePerso(-2.5f, -0.5f, -6.5f, 1.f);
    draw::DrawCubePerso(-3.5f, -0.5f, -6.5f, 1.f);

    delete[] dirPos;
    delete[]dirP;
    delete[] ambPos;
    delete[] ambP;

    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHTING);
}

Object::Object(float x, float y, float z, float rX, float rY, float rZ, float sX, float sY, float sZ, Object* parent)
{
    TRS = Matrix4x4TRS(x, y, z, rX, rY, rZ, sX, sY, sZ);

    if (parent != nullptr)
    {
        TRS = parent->TRS * TRS;
    }
}

void Object::DrawCube()
{
    glLoadMatrixf(&Matrix4x4Transpose(TRS).elements[0]);

    glBegin(GL_QUADS);
    glColor3f(1.f, 1.f, 1.f);
    glVertex3f(-0.5f, -0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, -0.5f, 0.5f);

    glColor3f(1.f, 0.f, 0.f);
    glVertex3f(0.5f, -0.5f, -0.5f);
    glVertex3f(0.5f, -0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, -0.5f);

    glColor3f(0.f, 0.f, 1.f);
    glVertex3f(-0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, -0.5f);
    glVertex3f(-0.5f, 0.5f, -0.5f);

    glColor3f(0.f, 1.f, 0.f);
    glVertex3f(-0.5f, -0.5f, 0.5f);
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f(0.5f, -0.5f, -0.5f);
    glVertex3f(0.5f, -0.5f, 0.5f);

    glColor3f(1.f, 0.6f, 0.072f);
    glVertex3f(-0.5f, -0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f, -0.5f);
    glVertex3f(-0.5f, -0.5f, -0.5f);

    glColor3f(1.f, 1.f, 0.f);
    glVertex3f(-0.5f, -0.5f, -0.5f);
    glVertex3f(-0.5f, 0.5f, -0.5f);
    glVertex3f(0.5f, 0.5f, -0.5f);
    glVertex3f(0.5f, -0.5f, -0.5f);
    glEnd();

    /*Vector4D p1 = TRS * Vector4D{-0.5f, -0.5f, 0.5f, 1.f};
    Vector4D p2 = TRS * Vector4D{ -0.5f, 0.5f, 0.5f, 1.f };
    Vector4D p3 = TRS * Vector4D{ 0.5f, 0.5f, 0.5f, 1.f };
    Vector4D p4 = TRS * Vector4D{ 0.5f, -0.5f, 0.5f, 1.f };
    Vector4D p5 = TRS * Vector4D{ -0.5f, -0.5f, -0.5f, 1.f };
    Vector4D p6 = TRS * Vector4D{ -0.5f, 0.5f, -0.5f, 1.f };
    Vector4D p7 = TRS * Vector4D{ 0.5f, 0.5f, -0.5f, 1.f };
    Vector4D p8 = TRS * Vector4D{ 0.5f, -0.5f, -0.5f, 1.f };

    glBegin(GL_QUADS);
    glColor3f(1.f, 1.f, 1.f);
    glVertex3f(p5.x, p5.y, p5.z);
    glVertex3f(p6.x, p6.y, p6.z);
    glVertex3f(p7.x, p7.y, p7.z);
    glVertex3f(p8.x, p8.y, p8.z);

    glColor3f(1.f, 0.f, 0.f);
    glVertex3f(p5.x, p5.y, p5.z);
    glVertex3f(p6.x, p6.y, p6.z);
    glVertex3f(p2.x, p2.y, p2.z);
    glVertex3f(p1.x, p1.y, p1.z);

    glColor3f(0.f, 0.f, 1.f);
    glVertex3f(p7.x, p8.y, p7.z);
    glVertex3f(p8.x, p7.y, p8.z);
    glVertex3f(p3.x, p3.y, p3.z);
    glVertex3f(p4.x, p4.y, p4.z);

    glColor3f(0.f, 1.f, 0.f);
    glVertex3f(p1.x, p1.y, p1.z);
    glVertex3f(p2.x, p2.y, p2.z);
    glVertex3f(p3.x, p3.y, p3.z);
    glVertex3f(p4.x, p4.y, p4.z);

    glColor3f(1.f, 0.6f, 0.072f);
    glVertex3f(p1.x, p1.y, p1.z);
    glVertex3f(p4.x, p4.y, p4.z);
    glVertex3f(p8.x, p8.y, p8.z);
    glVertex3f(p5.x, p5.y, p5.z);

    glColor3f(1.f, 1.f, 0.f);
    glVertex3f(p2.x, p2.y, p2.z);
    glVertex3f(p3.x, p3.y, p3.z);
    glVertex3f(p7.x, p7.y, p7.z);
    glVertex3f(p6.x, p6.y, p6.z);*/
    glFlush();
}

void Object::DrawSphere(int longitudeResolution, int latitudeResolution)
{
    glBegin(GL_QUADS);

    float currentAngle = PI / 2.f;
    float radius = 0.5f;

    for (int i = 0; i < latitudeResolution; i++)
    {
        float currentAngle1 = 2.f * PI;

        for (int j = 0; j < longitudeResolution; j++)
        {
            Vector4D p1 = TRS * Vector4D{ radius * cosf(currentAngle) * cosf(currentAngle1), radius * sinf(currentAngle), radius * cosf(currentAngle) * sinf(currentAngle1), 1.f };
            Vector4D p2 = TRS * Vector4D{ radius * cosf(currentAngle) * cosf(currentAngle1 + ((2.f * PI) / longitudeResolution)), radius * sinf(currentAngle), radius * cosf(currentAngle) * sinf(currentAngle1 + ((2.f * PI) / longitudeResolution)), 1.f };
            Vector4D p3 = TRS * Vector4D{ radius * cosf(currentAngle - (PI / latitudeResolution)) * cosf(currentAngle1 + ((2.f * PI) / longitudeResolution)), radius * sinf(currentAngle - (PI / latitudeResolution)), radius * cosf(currentAngle - (PI / latitudeResolution)) * sinf(currentAngle1 + ((2.f * PI) / longitudeResolution)), 1.f };
            Vector4D p4 = TRS * Vector4D{ radius * cosf(currentAngle - (PI / latitudeResolution)) * cosf(currentAngle1), radius * sinf(currentAngle - (PI / latitudeResolution)), radius * cosf(currentAngle - (PI / latitudeResolution)) * sinf(currentAngle1), 1.f };

            glColor3f(0.f, 0.f, 1.f);
            glVertex3f(p1.x, p1.y, p1.z);
            //glColor3f(0.f, 1.f, 0.f);
            glVertex3f(p2.x, p2.y, p2.z);
            //glColor3f(0.f, 0.f, 1.f);
            glVertex3f(p3.x, p3.y, p3.z);
            //glColor3f(1.f, 1.f, 1.f);
            glVertex3f(p4.x, p4.y, p4.z);
            currentAngle1 += (2.f * PI) / longitudeResolution;
        }
        currentAngle -= PI / latitudeResolution;
    }

    glEnd();
}
