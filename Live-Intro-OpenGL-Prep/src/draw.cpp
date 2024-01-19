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
{
	float time = glutGet(GLUT_ELAPSED_TIME);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glRotatef(time * 0.02f, 0, 1, 0.1);
	glRotatef(time * 0.03f, 0, 0, 1);
	glRotatef(time * 0.02f, 1, 0, 0.1);

	glMatrixMode(GL_PROJECTION);
	glBegin(GL_QUADS);

	float currentAngle = PI / 2.f;
	float radius = 0.5f;

	for (int i = 0; i < latitudeResolution; i++)
	{
		float currentAngle1 = 2.f * PI;

		for (int j = 0; j < longitudeResolution; j++)
		{
			glColor3f(1.f, 0.f, 0.f);
			glVertex3f(radius * cosf(currentAngle) * cosf(currentAngle1), radius * sinf(currentAngle), radius * cosf(currentAngle) * sinf(currentAngle1));
			glColor3f(0.f, 1.f, 0.f);
			glVertex3f(radius * cosf(currentAngle) * cosf(currentAngle1 + ((2.f * PI) / longitudeResolution)), radius * sinf(currentAngle), radius * cosf(currentAngle) * sinf(currentAngle1 + ((2.f * PI) / longitudeResolution)));
			glColor3f(0.f, 0.f, 1.f);
			glVertex3f(radius * cosf(currentAngle - (PI / latitudeResolution)) * cosf(currentAngle1 + ((2.f * PI) / longitudeResolution)), radius * sinf(currentAngle - (PI / latitudeResolution)), radius * cosf(currentAngle - (PI / latitudeResolution)) * sinf(currentAngle1 + ((2.f * PI) / longitudeResolution)));
			glColor3f(1.f, 1.f, 1.f);
			glVertex3f(radius * cosf(currentAngle - (PI / latitudeResolution)) * cosf(currentAngle1), radius * sinf(currentAngle - (PI / latitudeResolution)), radius * cosf(currentAngle - (PI / latitudeResolution)) * sinf(currentAngle1));
			currentAngle1 += (2.f * PI) / longitudeResolution;
		}
		currentAngle -= PI / latitudeResolution;
	}

	glEnd();
}
// Draw a sphere with points
void draw::drawPointSphere(int longitudeResolution, int latitudeResolution)
{
	float time = glutGet(GLUT_ELAPSED_TIME);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glRotatef(time * 0.02f, 0, 1, 0.1);
	glRotatef(time * 0.03f, 0, 0, 1);
	glRotatef(time * 0.02f, 1, 0, 0.1);

	glMatrixMode(GL_PROJECTION);
	glBegin(GL_POINTS);
	glColor3f(1.f, 0.6f, 0.072f);

	float currentAngle = PI / 2.f;
	float radius = 0.5f;

	for (int i = 1; i <= latitudeResolution; i++)
	{
		float currentAngle1 = 2.f * PI;

		for (int j = 1; j <= longitudeResolution; j++)
		{
			glVertex3f(radius * cosf(currentAngle) * cosf(currentAngle1), radius * sinf(currentAngle), radius * cosf(currentAngle) * sinf(currentAngle1));
			currentAngle1 += currentAngle1 / longitudeResolution;
		}
		currentAngle += PI / latitudeResolution;
	}

	glEnd();
}
// Draw cone primitive (res = )
void draw::drawCone(int res)
{
	float time = glutGet(GLUT_ELAPSED_TIME);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glRotatef(time * 0.02f, 0, 1, 0.1);
	glRotatef(time * 0.03f, 0, 0, 1);
	glRotatef(time * 0.02f, 1, 0, 0.1);
	glScalef(0.5f, 0.5f, 0.5f);

	glMatrixMode(GL_PROJECTION);
	glBegin(GL_TRIANGLES);

	float top = 0.5f;
	float radius = 0.5f;
	float angle = 2.f * PI;

	for (int i = 0; i < res; i++)
	{
		glColor3f(1.f, 0.6f, 0.072f);
		glVertex3f(top, top, top);
		glColor3f(1.f, 1.f, 0.f);
		glVertex3f(radius * cosf(angle) + radius, 0.f, radius * sinf(angle) + radius);
		glColor3f(1.f, 0.f, 0.f);
		glVertex3f(radius * cosf(angle + ((2.f * PI) / res)) + radius, 0.f, radius * sinf(angle + ((2.f * PI) / res)) + radius);
		glColor3f(1.f, 0.6f, 0.072f);
		glVertex3f(top, 0.f, top);
		glColor3f(1.f, 1.f, 0.f);
		glVertex3f(radius * cosf(angle) + radius, 0.f, radius * sinf(angle) + radius);
		glColor3f(1.f, 0.f, 0.f);
		glVertex3f(radius * cosf(angle + ((2.f * PI) / res)) + radius, 0.f, radius * sinf(angle + ((2.f * PI) / res)) + radius);
		angle += (2.f * PI) / res;
	}

	glEnd();
}
// Draw gizmo (3 axes from 0.0 to 1.0 of different color)
void draw::drawGizmo()
{}
