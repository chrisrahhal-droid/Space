#include <GL/glut.h>
#include <cmath>
#include <string>
#include "callbacks.h"
#include "globals.h"
#include "draw2d.h"
#include "draw3d.h"
using namespace std;

static void draw3DPlanetView()
{
    Planet &p = planets[selectedPlanet];

    glClearColor(0.02f, 0.02f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    drawStars();

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 1.0, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0, 0.6, 4.2, 0, 0, 0, 0, 1, 0);

    GLfloat lightPos[] = {4.0f, 4.0f, 4.0f, 1.0f};
    GLfloat ambient[] = {0.15f, 0.15f, 0.15f, 1.0f};
    GLfloat diffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    glPushMatrix();
    glRotatef(planetRotation, 0.0f, 1.0f, 0.0f);
    glColor3f(p.r, p.g, p.b);
    glutSolidSphere(0.75, 64, 64);
    if (p.name == "Saturn")
        drawSaturnRings3D();
    glPopMatrix();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    int winW = glutGet(GLUT_WINDOW_WIDTH);
    int winH = glutGet(GLUT_WINDOW_HEIGHT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, winW, 0, winH, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float y = (float)winH - 48;
    drawBitmapText(p.name, 30, y, GLUT_BITMAP_TIMES_ROMAN_24, 28, p.r + 0.1f, p.g + 0.1f, p.b + 0.1f);
    drawBitmapText(p.info, 30, y, GLUT_BITMAP_HELVETICA_12, 20, 0.80f, 0.80f, 0.80f);

    string nav = "Arrow keys: navigate planets 0: back ESC: quit";
    glColor3f(0.45f, 0.45f, 0.45f);
    glRasterPos2f(14, 12);
    for (char c : nav)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, c);
    }
    string badge = to_string(selectedPlanet + 1) + " / 8";
    glColor3f(0.55f, 0.55f, 0.55f);
    glRasterPos2f((float)winW - 50, 12);
    for (char c : badge)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    glutSwapBuffers();
}

static void draw2DSolarSystem()
{
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glClearColor(0.02f, 0.02f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    drawStars();
    for (auto &p : planets)
        drawOrbit(p.orbitRadius);

    Planet &earth = planets[2];
    float ex = earth.orbitRadius * cosf(earth.angle);
    float ey = earth.orbitRadius * sinf(earth.angle);

    glColor3f(0.18f, 0.18f, 0.18f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 64; i++)
    {
        float a = 2.0f * PI * i / 64;
        glVertex2f(ex + MOON_ORBIT * cosf(a), ey + MOON_ORBIT * sinf(a));
    }
    glEnd();

    drawSun();
    for (auto &p : planets)
        drawTrail(p.trail, p.r, p.g, p.b);

    for (auto &p : planets)
    {
        float x = p.orbitRadius * cosf(p.angle);
        float y = p.orbitRadius * sinf(p.angle);
        if (p.name == "Saturn")
            drawSaturnRings2D(x, y);
        drawCircle(x, y, p.size, p.r, p.g, p.b);
        drawLabel(x, y, p.size, p.name);
    }

    float mx = ex + MOON_ORBIT * cosf(moonAngle);
    float my = ey + MOON_ORBIT * sinf(moonAngle);
    drawCircle(mx, my, MOON_SIZE, 0.75f, 0.75f, 0.75f);
    drawLabel(mx, my, MOON_SIZE, "Moon");

    int winW = glutGet(GLUT_WINDOW_WIDTH);
    int winH = glutGet(GLUT_WINDOW_HEIGHT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, winW, 0, winH, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glColor3f(0.40f, 0.40f, 0.40f);
    string hint = "1-8: View planet in 3D | SPACE: Pause | +/-: Speed | R: Reset | ESC: Quit";
    glRasterPos2f(10, 10);
    for (char c : hint)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, c);

    glutSwapBuffers();
}

void display()
{
    if (selectedPlanet >= 0)
    {
        draw3DPlanetView();
    }
    else
    {
        draw2DSolarSystem();
    }
}

void update(int value)
{
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (now - lastTime) / 1000.0f;
    lastTime = now;
    if (!paused)
    {
        for (auto &p : planets)
        {
            p.angle += p.speed * dt * timeScale;
            float x = p.orbitRadius * cosf(p.angle);
            float y = p.orbitRadius * sinf(p.angle);
            p.trail.push_back({x, y});
            if ((int)p.trail.size() > TRAIL_LENGTH)
                p.trail.pop_front();
        }
        moonAngle += MOON_SPEED * dt * timeScale;
    }
    if (selectedPlanet >= 0)
    {
        planetRotation += 18.0f * dt;
    }
    glutPostRedisplay();
    glutTimerFunc(17, update, 0);
}

void keyboard(unsigned char key, int x, int y)
{
    if (key >= '1' && key <= '8')
    {
        selectedPlanet = key - '1';
        planetRotation = 0.0f;
        return;
    }
    switch (key)
    {
    case '0':
        selectedPlanet = -1;
        break;
    case ' ':
        paused = !paused;
        break;
    case '+':
    case '=':
        timeScale = fminf(timeScale * 1.5f, 20.0f);
        break;
    case '-':
        timeScale = fmaxf(timeScale / 1.5f, 0.05f);
        break;
    case 'r':
    case 'R':
        timeScale = 1.0f;
        break;
    case 27:
        exit(0);
        break;
    }
}

void specialKeys(int key, int x, int y)
{
    if (selectedPlanet < 0)
        return;
    if (key == GLUT_KEY_LEFT)
    {
        selectedPlanet = (selectedPlanet + 7) % 8;
    }
    if (key == GLUT_KEY_RIGHT)
    {
        selectedPlanet = (selectedPlanet + 1) % 8;
    }
    planetRotation = 0.0f;
}

void reshape(int w, int h)
{
    int size = (w < h) ? w : h;
    int xOffset = (w - size) / 2;
    int yOffset = (h - size) / 2;
    glViewport(xOffset, yOffset, size, size);
}