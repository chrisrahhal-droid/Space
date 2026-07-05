#include <GL/glut.h>
#include "globals.h"
#include "callbacks.h"
using namespace std;
void initStars();
void initPlanets();

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 900);
    glutCreateWindow("Solar System — OpenGL + GLUT");
    initStars();
    initPlanets();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutReshapeFunc(reshape);
    lastTime = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}