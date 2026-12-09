#pragma once
#include "Cell.h"
#include "MapNoise.h"
#include "Map.h"

class Object;
class Player;

class MapManager
{
private:
    MapManager();
    static MapManager* instance;
    MapNoise* noiseGenerator;

    Map* baseMap;

    int borderRadious;

    bool findCoordinates(const Cell * cell, int * x, int * y);
    bool copyMapCellPointers(const Map* mapA, Map* mapB, int mapAx, int mapAy);

    bool startMap(Map* map);
    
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

    bool getSubMap(const Cell * cornerA, const Cell * cornerB, Map * map, int padding);

    Cell * findCellbyObject(const Object * object);
    Cell * findCellbyPlayer(const Player * player);
    Cell * getCellByIndex(int x, int y);
    Cell * getRandomCell();
    Cell * getPlayerFreeCellNearby(Cell * cell);
    Cell * getMapCenter();

    std::vector<Cell *> getPOIinRadius(Cell* center, int radius);
    std::vector<Cell *> getPOIinRadius(int x, int y, int radius);

    //Returns a bit mask -> 00 = no success - 01 = object success - 10 = player success - 11 = both success
    int placeOnRandomCell(Object * object, Player * player);
};

