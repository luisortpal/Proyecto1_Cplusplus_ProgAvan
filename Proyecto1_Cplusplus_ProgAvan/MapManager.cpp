#include "MapManager.h"
#include <cstdlib>
#include <omp.h>
#include <iostream>

MapManager* MapManager::instance = nullptr;

MapManager::MapManager()
{
    baseMap = nullptr;
    noiseGenerator = MapNoise::getInstance();
}

bool MapManager::findCoordinates(const Cell* cell, int* x, int* y)
{
    return this->baseMap->findCoordinates(cell, x, y);
}

bool MapManager::copyMapCellPointers(const Map* mapA, Map* mapB, int mapAx, int mapAy)
{
    bool returnValue = false;

    int x, y, i, j;

    if (mapA != nullptr && mapB != nullptr && mapA->getWidth() > mapAx && mapA->getHeight() > mapAy) {
        for (x = mapAx, i = 0; x < mapA->getWidth() && i < mapB->getWidth(); x++, i++) {
            for (y = mapAy, j = 0; y < mapA->getHeight() && j < mapB->getHeight(); y++, j++) {
                mapB->cells[i][j] = mapA->cells[x][y];
            }
        }
        returnValue = true;
    }
    
    return returnValue;
}

bool MapManager::startMap(Map* map)
{
    if (map == nullptr) {
        return false;
    }

    noiseGenerator->generateRandomSeed();

    for (int x = 0; x < map->getWidth(); x++) {
        for (int y = 0; y < map->getHeight(); y++) {
            map->cells[x][y] = new Cell(x, y);
        }
    }
#pragma omp parallel num_threads(map->getWidth() * map->getHeight())
    {
        int threadID = omp_get_thread_num();
        int x = threadID % map->getWidth();
        int y = threadID / map->getWidth();
        map->cells[x][y]->setHeight(noiseGenerator->generateNoise(x, y));
    }

    return true;
}

/* Singleton reference */
MapManager* MapManager::getInstance()
{
    if (instance == nullptr)
        instance = new MapManager();
    return instance;
}

bool MapManager::start(int width, int height)
{
    if (this->baseMap == nullptr) {
        this->baseMap = new Map(width, height);
    }

    borderRadious = 0;

    return startMap(this->baseMap);
}

void MapManager::update()
{
    borderRadious++;
    for(int x = 0; x < this->baseMap->getWidth(); x++){
        for(int y = 0; y < this->baseMap->getHeight(); y++){
            if( x < borderRadious || -(x - this->baseMap->getWidth()) <= borderRadious ||
                y < borderRadious || -(y - this->baseMap->getHeight()) <= borderRadious){
                baseMap->cells[x][y]->setOutside(true);
            }
        }
    }
}

std::string MapManager::toString()
{
    return this->baseMap->toString();
}

bool MapManager::getSubMap(const Cell* cornerA, const Cell* cornerB, Map* map, int padding)
{
    bool returnValue = false;
    int cornerAx = 0, cornerAy = 0, cornerBx = 0, cornerBy = 0;
    int minX = 0, maxX = 0, minY = 0, maxY = 0;
    if (cornerA != nullptr && cornerB != nullptr && map != nullptr) {
        if (this->findCoordinates(cornerA, &cornerAx, &cornerAy)) {
            if (this->findCoordinates(cornerB, &cornerBx, &cornerBy)) {
                minX = std::min(cornerAx, cornerBx);
                maxX = std::max(cornerAx, cornerBx);
                minY = std::min(cornerAy, cornerBy);
                maxY = std::max(cornerAy, cornerBy);

                minX = std::max(0, minX - padding);
                maxX = std::min(this->baseMap->getWidth(), maxX + padding);
                minY = std::max(0, minY - padding);
                maxY = std::min(this->baseMap->getHeight(), maxY + padding);

                if (map->setupMemory(maxX - minX, maxY - minY, false)) {
                    if (copyMapCellPointers(this->baseMap, map, minX, minY)) {
                        returnValue = true;
                    }
                }
            }
        }
    }
    return returnValue;
}

bool MapManager::findCellbyObject(const void* object, Cell** cell)
{
    bool returnValue = false;

    if (object != nullptr && cell != nullptr && this->baseMap->cells != nullptr) {
        for (int x = 0; x < this->baseMap->getWidth() && !returnValue; x++) {
            for (int y = 0; y < this->baseMap->getHeight() && !returnValue; y++) {
                if (this->baseMap->cells[x][y]->getObject() == object) {
                    *cell = this->baseMap->cells[x][y];
                    returnValue = true;
                }
            }
        }
    }
    return returnValue;
}

bool MapManager::findCellbyPlayer(const void* player, Cell** cell)
{
    bool returnValue = false;

    if (player != nullptr && cell != nullptr && this->baseMap->cells != nullptr) {
        for (int x = 0; x < this->baseMap->getWidth() && !returnValue; x++) {
            for (int y = 0; y < this->baseMap->getHeight() && !returnValue; y++) {
                if (this->baseMap->cells[x][y]->getPlayer() == player) {
                    *cell = this->baseMap->cells[x][y];
                    returnValue = true;
                }
            }
        }
    }
    return returnValue;
}

bool MapManager::getCellByIndex(int x, int y, Cell** cell)
{
    bool returnValue = false;
    if (x >= 0 && x < this->baseMap->getWidth() && y >= 0 && y < this->baseMap->getHeight()) {
        *cell = this->baseMap->cells[x][y];
        returnValue = true;
    }
    return returnValue;
}
