#pragma once
#include "Map.h"

class Astar
{
private:
	bool shouldPaintPath;
	float heuristic(int startX, int startY, int endX, int endY);

	const int dx[4] = { 0, 0, -1, 1 };
	const int dy[4] = { -1, 1, 0, 0 };
	
public:
	float calculateCostfromAtoB(Map* map, Cell* cellA, Cell* cellB);
	Cell* traversefromAtoB(Map* map, Cell* cellA, Cell* cellB, float movementValue);

	Astar();
	~Astar();

	void setPaint(bool shouldPaint);
};