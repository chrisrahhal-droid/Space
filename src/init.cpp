#include <cstdlib>
#include "globals.h"
#include "init.h"
void initStars() {
    srand(42);
    for (int i = 0; i < 250; i++) {
        Star s;
        s.x = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
        s.y = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
        s.brightness = 0.3f + ((float)rand() / RAND_MAX) * 0.7f;
        stars.push_back(s);
    }
}

void initPlanets() {
    planets = {
        { 0.15f, 0.014f, 4.74f, 0.0f, 0.70f, 0.70f, 0.70f, "Mercury",
          "closest planet to the Sun\nTemp: -180 to 430 C" },
        { 0.23f, 0.022f, 3.50f, 1.0f, 0.95f, 0.75f, 0.30f, "Venus",
          "hottestplanet in the system\nAvg temp: 465 C" },
        { 0.32f, 0.024f, 2.98f, 2.0f, 0.20f, 0.50f, 1.00f, "Earth",
          "only known planet with life\nHas 1 moon" },
        { 0.41f, 0.018f, 2.41f, 0.5f, 0.85f, 0.35f, 0.20f, "Mars",
          "the Red Planet\nhome of Olympus Mons" },
        { 0.54f, 0.052f, 1.31f, 1.5f, 0.80f, 0.60f, 0.40f, "Jupiter",
          "Largest planet in the system\n95 known moons" },
        { 0.65f, 0.043f, 0.97f, 2.5f, 0.92f, 0.82f, 0.55f, "Saturn",
          "famous for its ring system\nleast dense planet" },
        { 0.75f, 0.031f, 0.68f, 3.0f, 0.55f, 0.85f, 0.95f, "Uranus",
          "rotates on its side\n13 known rings" },
        { 0.86f, 0.029f, 0.54f, 4.0f, 0.25f, 0.40f, 0.95f, "Neptune",
          "strongestwinds in the system\nUp to 2100 km/h" },
    };
}
