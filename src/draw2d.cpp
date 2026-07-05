#include <GL/glut.h>
#include <cmath>
#include "draw2d.h"
#include "globals.h"

void drawCircle(float cx, float cy, float radius, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= 64; i++) {
            float a = 2.0f * PI * i / 64;
            glVertex2f(cx + radius * cosf(a), cy + radius * sinf(a));
        }
    glEnd();
}

void drawOrbit(float radius) {
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 500; i++) {
            float a = 2.0 * PI * i / 500; 
            glVertex2f(radius * cosf(a), radius * sinf(a));
        }
    glEnd();
}

void drawSun() {
    drawCircle(0, 0, 0.090f, 0.8f, 0.5f, 0.0f);
    drawCircle(0, 0, 0.075f, 0.9f, 0.7f, 0.0f);
    drawCircle(0, 0, 0.060f, 1.0f, 0.95f, 0.2f);
}

void drawStars() {
    glPointSize(2.0f);
    glBegin(GL_POINTS);
        for (auto& s : stars) {
            glColor3f(s.brightness, s.brightness, s.brightness);
            glVertex2f(s.x, s.y);
        }
    glEnd();
}

void drawSaturnRings2D(float cx, float cy) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); //Final = Source * alpha + Background * (1 - alpha)
    float rx = 0.075f, ry = 0.022f;
    for (int ring = 0; ring < 3; ring++) {
        float scale = 1.0f + ring * 0.18f;
        float alpha = 0.7f  - ring * 0.15f;
        glColor4f(0.85f, 0.75f, 0.55f, alpha);
        glBegin(GL_LINE_LOOP);
            for (int i = 0; i < 128; i++) {
                float a = 2.0f * PI * i / 128;
                glVertex2f(cx + rx * scale * cosf(a), cy + ry * scale * sinf(a));
            }
        glEnd();
    }
    glDisable(GL_BLEND);
}

void drawLabel(float x, float y, float size, const string& name) {
    glColor3f(0.9f, 0.9f, 0.9f);
    glRasterPos2f(x + size + 0.012f, y + size + 0.012f);
    for (char c : name)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, c);
}

void drawTrail(const deque<pair<float,float>>& trail,float r, float g, float b) {
    if (trail.size() < 2) return;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    int n = (int)trail.size();
    glBegin(GL_LINE_STRIP);
        for (int i = 0; i < n; i++) {
            float alpha = (float)i / n * 0.55f;
            glColor4f(r, g, b, alpha);
            glVertex2f(trail[i].first, trail[i].second);
        }
    glEnd();
    glDisable(GL_BLEND);
}

void drawBitmapText(const string& text, float x, float& y,void* font, float lineHeight,float r, float g, float b) {
    glColor3f(r, g, b);
    string line;
    for (char c : text + "\n") {
        if (c == '\n') {
            glRasterPos2f(x, y);
            for (char lc : line)
                glutBitmapCharacter(font, lc);
            line.clear();
            y -= lineHeight;
        } else {
            line += c;
        }
    }
}