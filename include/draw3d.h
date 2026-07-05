#pragma once
#include <string>
using namespace std;
/**
 * Renders Saturn's ring system in 3D space.
 *
 * This function draws multiple concentric rings around Saturn using
 * semi-transparent quad strips. Each ring layer has increasing radius
 * and decreasing opacity to simulate depth and density variation.
 *
 * Key rendering features:
 * - Disables lighting to preserve flat ring appearance
 * - Enables alpha blending for transparency effects
 * - Uses circular parametric equations (cos/sin) for ring geometry
 * - Renders rings in the XZ plane (y = 0)
 *
 * Visual effect:
 * Creates a layered, semi-transparent ring system that mimics the
 * appearance of Saturn’s real planetary rings.
 */
void drawSaturnRings3D();
/**
 * Renders the 3D view of the currently selected planet.
 *
 * This function is responsible for rendering a complete 3D scene of a single
 * planet, including camera setup, lighting configuration, planet transformation,
 * and UI overlays.
 *
 * The rendering process includes:
 *
 * - Clearing color and depth buffers to prepare a fresh frame
 * - Rendering a static starfield background in orthographic projection
 * - Setting up a perspective camera using gluPerspective and gluLookAt
 * - Configuring a directional light source to simulate sunlight
 * - Rendering the selected planet as a rotating 3D sphere
 * - Optionally rendering Saturn’s ring system when applicable
 * - Switching back to 2D orthographic projection for UI rendering
 * - Displaying planet information, navigation hints, and index badge
 * - Swapping buffers to present the final rendered frame
 *
 * The function combines both 3D rendering and 2D overlay rendering in a
 * single pipeline while carefully managing OpenGL state transitions.
 */
static void draw3DPlanetView();