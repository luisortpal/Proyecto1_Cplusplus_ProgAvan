#include "MapNoise.h"

MapNoise* MapNoise::instance = nullptr;
FastNoiseLite* MapNoise::noise = nullptr;

MapNoise::MapNoise()
{
    noise = new FastNoiseLite();
    noise->SetNoiseType(FastNoiseLite::NoiseType_Perlin);
    noise->SetFrequency(0.1f);
}

/* Singleton reference */
MapNoise* MapNoise::getInstance()
{
    if (instance == nullptr)
        instance = new MapNoise();

    return instance;
}

float MapNoise::generateNoise(int x, int y)
{
    return noise->GetNoise((float)x, (float)y);
}
