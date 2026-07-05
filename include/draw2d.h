#pragma once
#include <string>
#include <deque>
using namespace std;
/**
 * Draws a filled 2D circle using a triangle fan primitive.
 *
 * This function approximates a circle by generating multiple vertices
 * along its circumference using trigonometric functions (cosine and sine),
 * then connecting them to the center point using GL_TRIANGLE_FAN.
 *
 * @param cx X-coordinate of the circle center
 * @param cy Y-coordinate of the circle center
 * @param radius Radius of the circle
 * @param r Red color component (0.0 to 1.0)
 * @param g Green color component (0.0 to 1.0)
 * @param b Blue color component (0.0 to 1.0)
 *
 * The circle is rendered in 2D space and used for drawing planets and the sun
 * in the solar system simulation.
 */
void drawCircle(float cx, float cy, float radius, float r, float g, float b);
/**
 * Draws a circular orbital path around the origin.
 *
 * This function renders a thin circular line representing a planet's orbit
 * using GL_LINE_LOOP. The orbit is approximated by sampling multiple points
 * along a circle using trigonometric functions.
 *
 * @param radius Distance from the origin defining the size of the orbit
 *
 * The orbit is centered at (0,0) and is used in the 2D solar system view
 * to visually represent planetary motion paths.
 */
void drawOrbit(float radius);
/**
 * Renders the Sun using layered circles to create a glowing effect.
 *
 * This function draws the Sun as a set of concentric circles with different
 * radius and color intensities. The layering technique simulates a simple
 * glow effect by combining darker outer layers with brighter inner layers.
 *
 * The Sun is positioned at the origin (0,0) in the 2D solar system view
 * and serves as the central body around which all planets orbit.
 */
void drawSun();
/**
 * Renders a static starfield background.
 *
 * This function draws a set of randomly generated stars stored in the
 * global `stars` container. Each star is rendered as a single point
 * with a brightness-based grayscale color to simulate depth and variation
 * in intensity.
 *
 * The stars are displayed in normalized 2D coordinates and remain fixed
 * in position, providing a static background for the solar system scene.
 */
void drawStars();
/**
 * Draws Saturn’s ring system in the 2D solar system view.
 *
 * This function renders multiple elliptical ring layers around Saturn
 * using line loops with blending enabled. Each ring is slightly scaled
 * and assigned decreasing transparency to simulate depth and material
 * density variation within the ring structure.
 *
 * @param cx X-coordinate of Saturn's center position
 * @param cy Y-coordinate of Saturn's center position
 *
 * The function uses additive blending to create a semi-transparent effect,
 * making the rings visually layered and more realistic within the 2D scene.
 */
void drawSaturnRings2D(float cx, float cy);
/**
 * Renders a text label next to a planetary body.
 *
 * This function displays the name of a celestial object using GLUT bitmap
 * fonts. The label is positioned slightly offset from the object's screen
 * coordinates to avoid overlapping with the rendered planet.
 *
 * @param x X-coordinate of the object position
 * @param y Y-coordinate of the object position
 * @param size Radius of the object used to compute label offset
 * @param name Text string representing the object's name
 *
 * The function renders each character individually using a bitmap font,
 * making it suitable for simple 2D annotations in the solar system view.
 */
void drawLabel(float x, float y, float size, const string& name);
/**
 * Renders the motion trail of a planet.
 *
 * This function draws a fading path representing the historical positions
 * of a moving celestial body. The trail is stored as a deque of 2D points
 * and rendered using a line strip with alpha blending to create a fade-out effect.
 *
 * @param trail Container holding past (x, y) positions of the object
 * @param r Red color component of the trail
 * @param g Green color component of the trail
 * @param b Blue color component of the trail
 *
 * The transparency of each segment increases with time, creating a visual
 * impression of motion direction and orbital history.
 */
void drawTrail(const deque<pair<float,float>>& trail,float r, float g, float b);
/**
 * Renders multi-line bitmap text on the screen.
 *
 * This function processes a string and renders it line by line using
 * GLUT bitmap fonts. It supports newline characters ('\n') to display
 * text across multiple lines.
 *
 * @param text The string to render (can contain '\n')
 * @param x X-coordinate of the starting position
 * @param y Y-coordinate (updated as lines are drawn downward)
 * @param font Pointer to GLUT bitmap font
 * @param lineHeight Vertical spacing between lines
 * @param r Red color component
 * @param g Green color component
 * @param b Blue color component
 *
 * The function updates the y-coordinate after each line, allowing
 * successive lines to be rendered below the previous ones.
 */
void drawBitmapText(const string& text, float x, float& y,void* font, float lineHeight,float r, float g, float b);
/**
 * Renders the complete 2D solar system simulation.
 *
 * This function is responsible for drawing the entire 2D representation of
 * the solar system, including background stars, planetary orbits, celestial
 * bodies, motion trails, and user interface elements.
 *
 * The rendering pipeline includes:
 *
 * - Disabling lighting and depth testing for flat 2D rendering
 * - Setting up an orthographic projection for screen-space rendering
 * - Clearing the screen with a space-like background color
 * - Rendering static starfield as the background layer
 * - Drawing circular orbit paths for all planets
 * - Computing Earth’s position to serve as reference for the Moon system
 * - Rendering the Moon’s orbit and its current position
 * - Drawing the Sun at the center of the system
 * - Rendering motion trails for all planets to visualize movement history
 * - Drawing each planet with its color, size, and optional Saturn rings
 * - Rendering planet labels for identification
 * - Switching to screen-space projection for UI rendering
 * - Displaying user controls and navigation hints
 * - Swapping buffers to present the final frame smoothly
 *
 * The function integrates physics-based orbital motion with real-time
 * rendering to simulate a dynamic and interactive solar system view.
 */
static void draw2DSolarSystem();