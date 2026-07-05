/**
 * Initializes a static starfield for the background.
 *
 * This function generates a fixed number of stars with pseudo-random
 * positions and brightness values. The random seed is fixed to ensure
 * reproducible results every time the program runs.
 *
 * Each star is assigned:
 * - A random X and Y position in normalized device coordinates (-1 to 1)
 * - A brightness value to simulate visual depth variation
 *
 * The generated stars are stored in the global `stars` container and used
 * as a static background in both 2D and 3D rendering modes.
 */
void initStars();
/**
 * Initializes the planetary system data.
 *
 * This function populates the global `planets` container with predefined
 * parameters for each planet in the solar system simulation.
 *
 * Each planet entry defines:
 * - Orbital radius (distance from the Sun)
 * - Angular speed (orbit velocity)
 * - Initial orbital angle
 * - Size scaling factor
 * - RGB color values for rendering
 * - Name of the planet
 * - Informational description text displayed in 3D mode
 *
 * This structured initialization allows the simulation to render all planets
 * consistently with their visual properties and motion behavior defined
 * in a single centralized location.
 */
void initPlanets();