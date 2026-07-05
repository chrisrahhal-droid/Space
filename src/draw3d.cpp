#include <GL/glut.h>
#include <cmath>
#include "draw3d.h"
#include "globals.h"
#include "draw2d.h"
using namespace std;

void drawSaturnRings3D()
{
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (int ring = 0; ring < 6; ring++)
    {
        float inner = 0.90f + ring * 0.12f;
        float outer = inner + 0.07f;
        float alpha = 0.65f - ring * 0.08f;
        glColor4f(0.85f, 0.75f, 0.55f, alpha);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 128; i++)
        {
            float a = 2.0f * PI * i / 128;
            glVertex3f(inner * cosf(a), 0.0f, inner * sinf(a));
            glVertex3f(outer * cosf(a), 0.0f, outer * sinf(a));
        }
        glEnd();
    }
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}
