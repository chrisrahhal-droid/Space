#include "globals.h"
using namespace std;

float timeScale      = 1.0f;
bool  paused         = false;
int   lastTime       = 0;
int   selectedPlanet = -1;
float planetRotation = 0.0f;
float moonAngle      = 0.0f;

vector<Planet>planets;
vector<Star>stars;