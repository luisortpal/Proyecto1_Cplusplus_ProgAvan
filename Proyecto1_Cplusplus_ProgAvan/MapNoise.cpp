#include "MapNoise.h"
#include <iostream>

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

void MapNoise::generateRandomSeed()
{
    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_int_distribution<std::mt19937::result_type> intDist(0, INT_MAX);
    noise->SetSeed(intDist(rng));
}

float MapNoise::generateNoise(int x, int y)
{
    return noise->GetNoise((float)x, (float)y);
}
