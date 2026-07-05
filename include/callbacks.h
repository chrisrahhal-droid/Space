#pragma once
/**
 * Main display callback responsible for rendering the current scene.
 *
 * This function acts as the central rendering switch between the 2D and 3D
 * visualization modes of the solar system simulation.
 *
 * Behavior:
 *
 * - If a planet is selected (`selectedPlanet >= 0`), the function renders the
 *   3D detailed view of that specific planet using `draw3DPlanetView()`.
 *
 * - If no planet is selected (`selectedPlanet < 0`), the function renders the
 *   full 2D solar system overview using `draw2DSolarSystem()`.
 *
 * This mechanism allows the application to seamlessly toggle between a
 * system-wide overview and an in-depth planetary view without restarting or
 * reinitializing the rendering context.
 */
void display();
/**
 * Updates the simulation state and drives the real-time animation loop.
 *
 * This function is repeatedly called by GLUT using a timer callback to
 * maintain continuous animation of the solar system simulation.
 *
 * Main responsibilities:
 *
 * - Computes the elapsed time (`dt`) between frames to ensure
 *   time-based (frame-rate independent) animation.
 *
 * - Updates each planet's orbital angle based on its speed and a global
 *   time scaling factor.
 *
 * - Recalculates each planet's position using circular motion equations
 *   (cosine and sine) to simulate orbital movement.
 *
 * - Stores the computed positions in a trail buffer to visualize
 *   motion history, while limiting its size to avoid uncontrolled growth.
 *
 * - Updates the Moon's orbital angle around Earth independently.
 *
 * - Rotates the selected planet in 3D view for visual realism.
 *
 * - Requests scene re-rendering using `glutPostRedisplay()` to reflect
 *   updated positions.
 *
 * - Re-registers itself using `glutTimerFunc()` to maintain a continuous
 *   animation loop at approximately 60 FPS.
 *
 * This function acts as the core simulation loop of the application,
 * synchronizing physics updates and rendering updates over time.
 */
void update(int value);
/**
 * Handles keyboard input for controlling the solar system simulation.
 *
 * This function processes standard ASCII keyboard inputs and provides
 * interactive control over planet selection, simulation speed, and
 * application state.
 *
 * Controls:
 *
 * - Keys '1' to '8':
 *   Selects a specific planet for 3D view mode. The selected index is
 *   computed by converting the character key to an integer index.
 *   Planet rotation is reset upon selection change.
 *
 * - Key '0':
 *   Returns to the full 2D solar system view by deselecting any planet.
 *
 * - Spacebar (' '):
 *   Toggles the simulation between paused and running states.
 *
 * - '+' or '=':
 *   Increases simulation speed by scaling `timeScale`, with an upper limit
 *   to prevent excessive acceleration.
 *
 * - '-':
 *   Decreases simulation speed, with a lower limit to maintain usability.
 *
 * - 'R' or 'r':
 *   Resets simulation speed to its default value.
 *
 * - ESC (ASCII 27):
 *   Terminates the application.
 *
 * This function provides real-time user interaction with the simulation,
 * enabling dynamic control over both visualization and temporal behavior.
 */
void keyboard(unsigned char key, int x, int y);
/**
 * Handles special keyboard inputs (arrow keys) for planet navigation in 3D view.
 *
 * This function processes non-ASCII keyboard inputs provided by GLUT, specifically
 * the left and right arrow keys, to navigate between planets in a circular manner.
 *
 * Behavior:
 *
 * - If no planet is currently selected (`selectedPlanet < 0`), the function exits
 *   immediately, as navigation is only relevant in 3D planet view mode.
 *
 * - Left Arrow Key:
 *   Moves selection to the previous planet in the list. The expression
 *   `(selectedPlanet + 7) % 8` ensures circular wrap-around so that navigating
 *   left from the first planet returns to the last planet.
 *
 * - Right Arrow Key:
 *   Moves selection to the next planet using `(selectedPlanet + 1) % 8`,
 *   maintaining circular navigation across the planet list.
 *
 * - After any navigation input, `planetRotation` is reset to 0 to restart
 *   the planet's rotation animation from a consistent state.
 *
 * This function enables smooth cyclic navigation through all planets in the
 * 3D visualization mode without index overflow or underflow.
 */
void specialKeys(int key, int x, int y);
/**
 * Handles window resizing while maintaining a centered square viewport.
 *
 * This function is called automatically whenever the application window is
 * resized. Its purpose is to preserve the aspect ratio of the rendered scene
 * and prevent distortion of circular and orbital shapes.
 *
 * Behavior:
 *
 * - Computes the largest possible square area that fits inside the new window
 *   dimensions by selecting the smaller of width or height.
 *
 * - Calculates horizontal and vertical offsets to center this square region
 *   within the full window area.
 *
 * - Updates the OpenGL viewport using `glViewport`, restricting rendering to
 *   the centered square region.
 *
 * This ensures that the solar system simulation maintains correct proportions
 * regardless of window resizing, avoiding stretching of graphical elements.
 */
void reshape(int w, int h);