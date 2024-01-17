#include "draw.hpp"
#include "freeglut/GL/freeglut.h"

constexpr float PI = 3.14159265359;

// Draw triangle with vertices at (-0.5, -0.5), (0.5, -0.5), (0.0, 0.5)
void draw::drawTriangle()
{}
// Draw quad centered (halfSize = 0.5)
void draw::drawQuad(float halfSize)
{}
// Draw a cube (res = number of subdivision on each axes)
void draw::drawCube(float resolutionX, float resolutionY, float resolutionZ)
{}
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
