// Live-Intro-OpenGL-Prep.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include "freeglut/GL/freeglut.h"
#include "src/draw.hpp"

void display();
void Reshape(int w, int h);
void Keyboard(unsigned char key, int x, int y);
void SpecialKeyboard(int key, int x, int y);
void Idle();
void Init();
void timer(int value) {
    glutPostRedisplay();
    glutTimerFunc(25, timer, 0);
}
float width;
float height;
int deltaTime;
int oldTime;
int goodTime;

int main(int argc, char *argv[])
{
    width = 1080;
    height = 720;

    glutInit(&argc, argv);
    Init();
    glutInitDisplayMode(GLUT_RGBA);
    glutInitWindowSize(width, height);
    glutInitWindowPosition(760, 360);

    glViewport(0, 0, width, height);

    glutCreateWindow("My GLUT Window");
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.2f, 0.2f, 0.2f,1.f);
    //glutReshapeFunc(Reshape);
    glutDisplayFunc(display);
    glutTimerFunc(25, timer, 0);
    glutPostRedisplay();
    glutKeyboardFunc(&Keyboard);
    glutSpecialFunc(&SpecialKeyboard);
    glutIdleFunc(&Idle);
    glutMainLoop();


    return 0;
}

void display() {
    float time = glutGet(GLUT_ELAPSED_TIME);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    /*glRotatef(time * 0.02f, 0, 1, 0.1);
    glRotatef(time * 0.03f, 0, 0, 1);
    glRotatef(time * 0.02f, 1, 0, 0.1);*/

    //glScalef(0.5f, 0.5f, 0.5f);
    
    //draw::drawTriangle();
    //draw::drawQuad();
    draw::drawCube(0.5f, 0.5f, 0.5f);
    //draw::drawSphere(50, 50);
    //draw::drawPointSphere(100, 100);
    //draw::drawCone(30);
    //draw::drawGizmo();
    
    //Utils function
    /*
    glTranslatef();
    glRotatef();
    glScalef();
    */
    //Don t forget to push
    
    
    glFlush();
    
}

void Reshape(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, w / h, 0.1, 100);
    glPushMatrix();
}

void Keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'o':
    case 'O':
        glOrtho(-1.0, 1.0, -1.0, 1.0, 5, 100);
        break;

    case 'p':
    case 'P':
        gluPerspective(90.0, 1.5, 0.5, 5.0);
        break;

    case 'n':
    case 'N':
        glRotatef(deltaTime * 1.f, 0.f, 1.f, 0.f);
        break;

    case 'm':
    case 'M':
        glRotatef(deltaTime * 1.f, 0.f, -1.f, 0.f);
        break;
    }
}

void SpecialKeyboard(int key, int x, int y)
{

}

void Idle()
{
    int time;

    time = glutGet(GLUT_ELAPSED_TIME);

    deltaTime = (time - oldTime);
    oldTime = time;
    /*if (deltaTime > 0)
        goodTime = deltaTime;
    else
        deltaTime = goodTime;*/

    //glutPostRedisplay();
    std::cout << deltaTime << std::endl;
}

void Init()
{
    oldTime = 0;
}

// Exécuter le programme : Ctrl+F5 ou menu Déboguer > Exécuter sans débogage
// Déboguer le programme : F5 ou menu Déboguer > Démarrer le débogage

// Astuces pour bien démarrer : 
//   1. Utilisez la fenêtre Explorateur de solutions pour ajouter des fichiers et les gérer.
//   2. Utilisez la fenêtre Team Explorer pour vous connecter au contrôle de code source.
//   3. Utilisez la fenêtre Sortie pour voir la sortie de la génération et d'autres messages.
//   4. Utilisez la fenêtre Liste d'erreurs pour voir les erreurs.
//   5. Accédez à Projet > Ajouter un nouvel élément pour créer des fichiers de code, ou à Projet > Ajouter un élément existant pour ajouter des fichiers de code existants au projet.
//   6. Pour rouvrir ce projet plus tard, accédez à Fichier > Ouvrir > Projet et sélectionnez le fichier .sln.
