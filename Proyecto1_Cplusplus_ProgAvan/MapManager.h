#pragma once
#include "Cell.h"
#include "MapNoise.h"

class MapManager
{
private:
    MapManager();
    static MapManager* instance;
    MapNoise* noiseGenerator;

    //Bi-Dimensional array pointer
    Cell*** cells;
    int width;
    int height;

    bool initCellsMemory(int width, int height);
    void cleanCellsMemory();
public:
    MapManager(const MapManager&) = delete;
    MapManager& operator=(const MapManager&) = delete;

    static MapManager* getInstance();

    /*
     * Cleans and initialises the cells, then generates noise to them
     *
     * @param width The width of the map to generate.
     * @param height The height of the map to generate.
     * @return true by default, false in case of error (memory management or otherwise).
     */
    bool start(int width, int height);

    void update();

    std::string toString();
};

