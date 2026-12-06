#include "Map.h"
#include <omp.h>

std::string Map::toString()
{
    std::string* cellChars = new std::string[this->height * this->width]();

#pragma omp parallel num_threads(this->width * this->height)
    {
        int threadID = omp_get_thread_num();
        cellChars[threadID] = this->cells[threadID % this->width][threadID / this->width]->toString();
    }

    std::string returnValue = "";
    for (int i = 0; i < this->height * this->width; i++) {
        returnValue = returnValue + cellChars[i];
        if ((i != 0) && ((i + 1) % this->width == 0)) {
            returnValue = returnValue + "\n";
        }
    }
    returnValue = returnValue + "\n";

    delete[] cellChars;

    return returnValue;
}

bool Map::findCoordinates(const Cell* cell, int* x, int* y)
{
    bool returnValue = false;

    if (cell != nullptr && x != nullptr && y != nullptr && this->cells != nullptr) {
        for (int i = 0; i < this->width && !returnValue; i++) {
            for (int j = 0; j < this->height && !returnValue; j++) {
                if (this->cells[i][j] == cell) {
                    *x = i;
                    *y = j;
                    returnValue = true;
                }
            }
        }
    }
    return returnValue;
}

bool Map::setupMemory(int newWidth, int newHeight, bool cleanInternalCells)
{
    bool returnValue = false;
    if (this->cells != nullptr) {
        if(cleanInternalCells){
            this->cleanCellsMemory();
        }
        this->cells == nullptr;
    }
    this->width = newWidth;
    this->height = newHeight;
    if (this->initCellsArrayMemory()) {
        returnValue = true;
    }
    return returnValue;
}

void Map::cleanCellsMemory()
{
    if (this->cells != nullptr && this->width > 0 && this->height > 0) {
        for (int x = 0; x < this->width; x++) {
            for (int y = 0; y < this->height; y++) {
                delete this->cells[x][y];
            }
        }
        for (int x = 0; x < this->width; x++) {
            free(this->cells[x]);
        }
        free(this->cells);
    }
}

bool Map::initCellsArrayMemory()
{
    this->cells = (Cell***)malloc(sizeof(Cell***) * this->width);
    if (this->cells == nullptr) {
        return false;
    }
    for (int x = 0; x < this->width; x++) {
        this->cells[x] = (Cell**)malloc(sizeof(Cell**) * this->height);
        if (this->cells[x] == nullptr) {
            return false;
        }
    }
    return true;
}

int Map::getWidth() const
{
    return this->width;
}

int Map::getHeight() const
{
    return this->height;
}


void Map::update(){
    for(int x = 0; x < this->getWidth(); x++){
        for(int y = 0; y < this->getHeight(); y++){
            cells[x][y]->update();
        }
    }
}

Map::Map(int width, int height)
{
    this->cells = nullptr;
    this->height = 0;
    this->width = 0;

    this->setupMemory(width, height);
}

Map::Map()
{
    this->cells = nullptr;
    this->height = 0;
    this->width = 0;
}