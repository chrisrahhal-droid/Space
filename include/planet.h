#pragma once
#include <string>
#include <deque>
#include <vector>
using namespace std;

const float PI = 3.14159265358979f;
const int TRAIL_LENGTH = 120;

struct Planet {
    float orbitRadius;
    float size;
    float speed;
    float angle;
    float r, g, b;
    string name;
    string info;
    deque<pair<float,float>> trail;
};

struct Star {
    float x, y, brightness;
};