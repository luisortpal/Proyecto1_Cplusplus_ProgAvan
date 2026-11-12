#pragma once
#include "FastNoiseLite.h"

class MapNoise
{
private:
    MapNoise();
    static MapNoise* instance;
    static FastNoiseLite* noise;
public:
    MapNoise(const MapNoise&) = delete;
    MapNoise& operator=(const MapNoise&) = delete;

    static MapNoise* getInstance();

    float generateNoise(int x, int y);
};

