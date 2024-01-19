#include "draw.hpp"
#include "freeglut/GL/freeglut.h"

constexpr float PI = 3.14159265359;

// Draw triangle with vertices at (-0.5, -0.5), (0.5, -0.5), (0.0, 0.5)
void draw::drawTriangle()
{
	glBegin(GL_TRIANGLES);
	glColor3f(0.75f, 0.25f, 0.5f);
	glVertex2f(-0.5f, -0.5f);
	glVertex2f(0.5f, -0.5f);
	glVertex2f(0.f, 0.5f);
	glEnd();
}
// Draw quad centered (halfSize = 0.5)
void draw::drawQuad(float halfSize)
{
	glBegin(GL_QUADS);
	glColor3f(0.4f, 0.8f, 0.1f);
	glVertex2f(-halfSize, -halfSize);
	glVertex2f(-halfSize, halfSize);
	glVertex2f(halfSize, halfSize);
	glVertex2f(halfSize, -halfSize);
	glEnd();
}
// Draw a cube (res = number of subdivision on each axes)
void draw::drawCube(float resolutionX, float resolutionY, float resolutionZ)
{
	float time = glutGet(GLUT_ELAPSED_TIME);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glRotatef(time * 0.02f, 0, 1, 0.1);
	glRotatef(time * 0.03f, 0, 0, 1);
	glRotatef(time * 0.02f, 1, 0, 0.1);

	glMatrixMode(GL_PROJECTION);

	glBegin(GL_QUADS);
	glColor3f(1.f, 1.f, 1.f);
	glVertex3f(-resolutionX, -resolutionY, resolutionZ);
	glVertex3f(-resolutionX, resolutionY, resolutionZ);
	glVertex3f(resolutionX, resolutionY, resolutionZ);
	glVertex3f(resolutionX, -resolutionY, resolutionZ);
	
	glColor3f(1.f, 0.f, 0.f);
	glVertex3f(resolutionX, -resolutionY, -resolutionZ);
	glVertex3f(resolutionX, -resolutionY, resolutionZ);
	glVertex3f(resolutionX, resolutionY, resolutionZ);
	glVertex3f(resolutionX, resolutionY, -resolutionZ);

	glColor3f(0.f, 0.f, 1.f);
	glVertex3f(-resolutionX, resolutionY, resolutionZ);
	glVertex3f(resolutionX, resolutionY, resolutionZ);
	glVertex3f(resolutionX, resolutionY, -resolutionZ);
	glVertex3f(-resolutionX, resolutionY, -resolutionZ); 
	
	glColor3f(0.f, 1.f, 0.f);
	glVertex3f(-resolutionX, -resolutionY, resolutionZ);
	glVertex3f(-resolutionX, -resolutionY, -resolutionZ);
	glVertex3f(resolutionX, -resolutionY, -resolutionZ);
	glVertex3f(resolutionX, -resolutionY, resolutionZ);

	glColor3f(1.f, 0.6f, 0.072f);
	glVertex3f(-resolutionX, -resolutionY, resolutionZ);
	glVertex3f(-resolutionX, resolutionY, resolutionZ);
	glVertex3f(-resolutionX, resolutionY, -resolutionZ);
	glVertex3f(-resolutionX, -resolutionY, -resolutionZ);

	glColor3f(1.f, 1.f, 0.f);
	glVertex3f(-resolutionX, -resolutionY, -resolutionZ);
	glVertex3f(-resolutionX, resolutionY, -resolutionZ);
	glVertex3f(resolutionX, resolutionY, -resolutionZ);
	glVertex3f(resolutionX, -resolutionY, -resolutionZ);
	glEnd();

}
// Draw sphere (longitudes, lattitudes)
void draw::drawSphere(int longitudeResolution, int latitudeResolution)
{}
// Draw a sphere with points
void draw::drawPointSphere(int longitudeResolution, int latitudeResolution)
{}
// Draw cone primitive (res = )
void draw::drawCone(int res)
{}
// Draw gizmo (3 axes from 0.0 to 1.0 of different color)
void draw::drawGizmo()
{}
