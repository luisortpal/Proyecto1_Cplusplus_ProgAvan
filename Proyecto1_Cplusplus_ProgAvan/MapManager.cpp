#include "MapManager.h"
#include <cstdlib>
#include <omp.h>
#include <iostream>

MapManager* MapManager::instance = nullptr;

MapManager::MapManager()
{
    borderRadious = 0;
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

    this->baseMap->update();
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

Cell * MapManager::findCellbyObject(const Object* object)
{
    Cell * returnValue = nullptr;

    if (object != nullptr && this->baseMap->cells != nullptr) {
        for (int x = 0; x < this->baseMap->getWidth() && returnValue == nullptr; x++) {
            for (int y = 0; y < this->baseMap->getHeight() && returnValue == nullptr; y++) {
                if (this->baseMap->cells[x][y]->getObject() == object) {
                    returnValue = this->baseMap->cells[x][y];
                }
            }
        }
    }

    return returnValue;
}

Cell * MapManager::findCellbyPlayer(const Player* player)
{
    Cell * returnValue = nullptr;

    if (player != nullptr && this->baseMap->cells != nullptr) {
        for (int x = 0; x < this->baseMap->getWidth() && returnValue == nullptr; x++) {
            for (int y = 0; y < this->baseMap->getHeight() && returnValue == nullptr; y++) {
                if (this->baseMap->cells[x][y]->getPlayer() == player) {
                    returnValue = this->baseMap->cells[x][y];
                }
            }
        }
    }

    return returnValue;
}

Cell * MapManager::getCellByIndex(int x, int y)
{
    Cell* returnValue = nullptr;

    if (x >= 0 && x < this->baseMap->getWidth() && y >= 0 && y < this->baseMap->getHeight()) {
        returnValue = this->baseMap->cells[x][y];
    }

    return returnValue;
}

Cell* MapManager::getRandomCell()
{
    int x = std::rand() % this->baseMap->getWidth();
    int y = std::rand() % this->baseMap->getHeight();

    return this->baseMap->cells[x][y];
}

Cell* MapManager::getPlayerFreeCellNearby(Cell* cell)
{
    Cell* returnValue = nullptr;
    int origX, origY;
    if (findCoordinates(cell, &origX, &origY)) {
        for (int x = -1; x < 2 && returnValue == nullptr; x++) {
            for (int y = -1; y < 2 && returnValue == nullptr; y++) {
                Cell* nearbyCell = getCellByIndex(origX + x, origY + y);
                if (nearbyCell != nullptr && nearbyCell->getPlayer() == nullptr) {
                    returnValue = nearbyCell;
                }
            }
        }
    }
    return returnValue;
}

Cell* MapManager::getMapCenter()
{
    return this->baseMap->cells[this->baseMap->getWidth()/2][this->baseMap->getHeight()/2];
}

std::vector<Cell*> MapManager::getPOIinRadius(Cell* center, int radius)
{
    int x, y;
    if (this->baseMap->findCoordinates(center, &x, &y)) {
        return getPOIinRadius(x, y, radius);
    } else {
        std::vector<Cell*> aux;
        return aux;
    }
}

std::vector<Cell *> MapManager::getPOIinRadius(int x, int y, int radius)
{
    std::vector<Cell *> returnValue;

    for (int i = 0; i < this->baseMap->getWidth(); i++) {
        for (int j = 0; j < this->baseMap->getHeight(); j++) {
            int dx = i - x;
            int dy = j - y;

            if ((dx * dx + dy * dy <= radius * radius) && (dx != 0 && dy != 0)) {
                void* object = this->baseMap->cells[i][j]->getObject();
                void* player = this->baseMap->cells[i][j]->getPlayer();
                if (object != nullptr || player != nullptr) {
                    returnValue.push_back(this->baseMap->cells[i][j]);
                }
            }
        }
    }

    return returnValue;
}

int MapManager::placeOnRandomCell(Object* object, Player* player)
{
    int returnValue = 0;
    Cell* randomCell = this->getRandomCell();;
    if (object != nullptr) {
        if (randomCell->getObject() == nullptr) {
            returnValue = randomCell->setObject(object);
        }
    }
    if (player != nullptr) {
        if (randomCell->getPlayer() == nullptr) {
            returnValue = randomCell->setObject(object) < 1 | returnValue;
        }
    }
    return returnValue;
}
