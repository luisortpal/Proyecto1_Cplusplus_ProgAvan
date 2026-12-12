#pragma once
#include <random>
#include "FastNoiseLite.h"

/** @defgroup Mapping The Map group
 *  This group handles the map generation and objects
 *  @{
 */

/**
 *  Defines the perlin noise object to generate maps with
 */
class MapNoise
{
private:
    /**
	 * Private MapNoise constructor, singleton instance
     * @see getInstance()
	 */
    MapNoise();
    /**
	 * the singleton instance
	 */
    static MapNoise* instance;
    /**
	 * the reference to the noiseLitle object
	 */
    static FastNoiseLite* noise;
public:
    MapNoise(const MapNoise&) = delete;
    MapNoise& operator=(const MapNoise&) = delete;

    /**
	 * static function to get singleton instance. Will initialise singleton if not already initialised
     * @see MapNoise()
	 * @return the singleton instance
	 */
    static MapNoise* getInstance();

     /**
	 * generates a random seed to be used for map generation on each call
     * @see generateNoise()
	 */
    void generateRandomSeed();

    /**
	 * generates noise for the given coordinates
     * 
     * @param x the x coordinate to generate noise for
     * @param y the y coordinate to generate noise for
     * @see generateRandomSeed()
	 * @return the generated perlin noise
	 */
    float generateNoise(int x, int y);
};

/** @} */