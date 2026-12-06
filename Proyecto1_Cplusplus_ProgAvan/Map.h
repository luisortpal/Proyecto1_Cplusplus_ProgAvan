#pragma once
#include "Cell.h"
class Map
{
private:
    int width;
    int height;

public:
    //Bi-Dimensional array pointer
    Cell*** cells;

    std::string toString();

    bool findCoordinates(const Cell* cell, int* x, int* y);
    bool setupMemory(int newWidth, int newHeight, bool cleanInternalCells = true);

    void cleanCellsMemory();

    bool initCellsArrayMemory();

    int getWidth() const;
    int getHeight() const;

    void update();

    Map(int width, int height);

    Map();


};

