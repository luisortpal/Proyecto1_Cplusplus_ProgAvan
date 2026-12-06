#pragma once
#include "Cell.h"
#include "MapNoise.h"
#include "Map.h"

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

    bool findCellbyObject(const void * object, Cell ** cell);
    bool findCellbyPlayer(const void * player, Cell ** cell);
    bool getCellByIndex(int x, int y, Cell** cell);

    //TODO: funcion de buscar objetos/jugadores alrededor de una célula, devolver lista con booleano de si esta fuera del muro o no

    //TODO: Place random -> Poner objetos o jugadores aleatoriamente
};

