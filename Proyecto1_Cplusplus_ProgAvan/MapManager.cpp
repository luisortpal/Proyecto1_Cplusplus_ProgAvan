#include "MapManager.h"
#include <cstdlib>

MapManager* MapManager::instance = nullptr;

MapManager::MapManager()
{
    cells = nullptr;
    noiseGenerator = MapNoise::getInstance();
    width = 0;
    height = 0;
}

bool MapManager::initCellsMemory(int width, int height)
{
    cells = (Cell***)malloc(sizeof(Cell***) * width);
    if (cells == nullptr) {
        return false;
    }
    for (int x = 0; x < width; x++) {
        cells[x] = (Cell**)malloc(sizeof(Cell**) * height);
        if (cells[x] == nullptr) {
            return false;
        }
    }
    return true;
}

void MapManager::cleanCellsMemory()
{
    if (cells != nullptr) {
        for (int x = 0; x < width; x++) {
            for (int y = 0; y < height; y++) {
                delete cells[x][y];
            }
        }
        for (int x = 0; x < width; x++) {
            free(cells[x]);
        }
        free(cells);
    }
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
    if (cells != nullptr) {
        cleanCellsMemory();
    }
    if (!initCellsMemory(width, height)) {
        return false;
    }

    this->width = width;
    this->height = height;

    noiseGenerator->generateRandomSeed();

    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            cells[x][y] = new Cell();

            cells[x][y]->setHeight(noiseGenerator->generateNoise(x, y));
        }
    }

    return true;
}

void MapManager::update()
{
}

std::string MapManager::toString()
{
    std::string returnValue = "";
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            returnValue.append(cells[x][y]->toString());
        }
        returnValue.append("\n");
    }
    return returnValue;
}
