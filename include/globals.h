#pragma once
#include "planet.h"
using namespace std;

extern float timeScale;
extern bool paused;
extern int lastTime;
extern int selectedPlanet;
extern float planetRotation;
extern float moonAngle;
const float MOON_ORBIT = 0.045f;
const float MOON_SIZE  = 0.008f;
const float MOON_SPEED = 13.0f;
extern vector<Planet> planets;
extern vector<Star> stars;