#include "Astar.h"
#include <queue>

#define DEBUGPAINT 1

// Private structs, defined in cpp file
struct Node
{
    Cell* cell;
    int x;
    int y;

    float gCost;
    float hCost;

    float getFCost() const
    {
        return gCost + hCost;
    }
};

struct CompareNode
{
    bool operator()(const Node& a, const Node& b) const
    {
        return a.getFCost() > b.getFCost();
    }
};

float Astar::heuristic(int startX, int startY, int endX, int endY)
{
    return std::abs(startX - endX) + std::abs(startY - endY);
};

float Astar::calculateCostfromAtoB(Map* map, Cell* cellA, Cell* cellB)
{
    float returnValue = 0;
    if (map != nullptr && cellA != nullptr && cellB != nullptr && cellA != cellB){
        int startX = -1, startY = -1;
        int endX = -1, endY = -1;

        if(map->findCoordinates(cellA, &startX, &startY) && map->findCoordinates(cellB, &endX, &endY)){
            
            // Priority queue: lowest F cost first.
            std::priority_queue<
                Node,
                std::vector<Node>,
                CompareNode
            > openSet;

            // Store best known G costs.
            std::vector<std::vector<float>> gCosts(
                map->getWidth(),
                std::vector<float>(
                    map->getHeight(),
                    std::numeric_limits<float>::max()
                )
            );

            // Closed list, mark already visited
            std::vector<std::vector<bool>> closedSet(
                map->getWidth(),
                std::vector<bool>(map->getHeight(), false)
            );

#if DEBUGPAINT == 1
            // Parents, stores the coordinates of the node from which we arrived at each position
            std::vector<std::vector<std::pair<int, int>>> parents(
                map->getWidth(),
                std::vector<std::pair<int, int>>(
                    map->getHeight(),
                    { -1, -1 }
                )
            );
#endif

            // Initialize start node cost
            gCosts[startX][startY] = 0.0f;

            openSet.push({
                cellA,
                startX,
                startY,
                0.0f,
                heuristic(startX, startY, endX, endY)
            });

            while (!openSet.empty() && returnValue == 0)
            {
                // Get node with lowest f score
                Node current = openSet.top();
                openSet.pop();

                int x = current.x;
                int y = current.y;

                //Mark as visited
                closedSet[x][y] = true;

                // Destination reached.
                if (x == endX && y == endY)
                {
                    returnValue = current.gCost;
#if DEBUGPAINT == 1
                    int pathX = endX;
                    int pathY = endY;

                    while (pathX != -1 && pathY != -1)
                    {
                        map->cells[pathX][pathY]->debug = 1;

                        auto parent = parents[pathX][pathY];

                        pathX = parent.first;
                        pathY = parent.second;
                    }
#endif
                } else {

                    // Explore neighboring cells.
                    for (int i = 0; i < 4; ++i)
                    {
                        int nx = x + dx[i];
                        int ny = y + dy[i];

                        // Check map boundaries.
                        if (nx < 0 || nx >= map->getWidth() ||
                            ny < 0 || ny >= map->getHeight())
                            continue;

                        Cell* neighbor = map->cells[nx][ny];

                        //sanity check
                        if (!neighbor)
                            continue;

                        if (closedSet[nx][ny])
                            continue;

                        // Calculate movement cost.
                        float movementCost = neighbor->getMovementDificulty();

                        float tentativeG =
                            current.gCost + movementCost;

                        if (tentativeG < gCosts[nx][ny])
                        {
                            gCosts[nx][ny] = tentativeG;
#if DEBUGPAINT == 1
                            parents[nx][ny] = { x, y };
#endif
                            Node next{};
                            next.cell = neighbor;
                            next.x = nx;
                            next.y = ny;
                            next.gCost = tentativeG;
                            next.hCost = heuristic(nx, ny, endX, endY);

                            openSet.push(next);
                        }
                    }
                }
            }

        }
    }
	return returnValue;
}

Cell* Astar::traversefromAtoB(Map* map, Cell* cellA, Cell* cellB, float movementValue)
{
    Cell* returnValue = nullptr;
#if DEBUGPAINT == 1
    // Parents, stores the coordinates of the node from which we arrived at each position
    std::vector<std::vector<std::pair<int, int>>> parents(
        map->getWidth(),
        std::vector<std::pair<int, int>>(
            map->getHeight(),
            { -1, -1 }
        )
    );
#endif
    if (map != nullptr && cellA != nullptr && cellB != nullptr && cellA != cellB && movementValue > 0) {
        int startX = -1, startY = -1;
        int endX = -1, endY = -1;

        if (map->findCoordinates(cellA, &startX, &startY) && map->findCoordinates(cellB, &endX, &endY)) {

            // Priority queue: lowest F cost first.
            std::priority_queue<
                Node,
                std::vector<Node>,
                CompareNode
            > openSet;

            // Store best known G costs.
            std::vector<std::vector<float>> gCosts(
                map->getWidth(),
                std::vector<float>(
                    map->getHeight(),
                    std::numeric_limits<float>::max()
                )
            );

            // Closed list, mark already visited
            std::vector<std::vector<bool>> closedSet(
                map->getWidth(),
                std::vector<bool>(map->getHeight(), false)
            );

            gCosts[startX][startY] = 0.0f;

            openSet.push({
                cellA,
                startX,
                startY,
                0.0f,
                heuristic(startX, startY, endX, endY)
                });

            // Best reachable cell found so far.
            returnValue = cellA;
            float bestHCost = heuristic(startX, startY, endX, endY);

            while (!openSet.empty())
            {
                Node current = openSet.top();
                openSet.pop();

                int x = current.x;
                int y = current.y;

                //Mark as visited
                closedSet[x][y] = true;

                // Update the best cell reachable within the movement budget.
                if (current.gCost <= movementValue)
                {
                    if (current.hCost < bestHCost)
                    {
                        bestHCost = current.hCost;
                        returnValue = current.cell;
                    }
                }

                // Explore neighboring cells.
                for (int i = 0; i < 4; ++i)
                {
                    int nx = x + dx[i];
                    int ny = y + dy[i];

                    if (nx < 0 || nx >= map->getWidth() ||
                        ny < 0 || ny >= map->getHeight())
                        continue;

                    Cell* neighbor = map->cells[nx][ny];

                    if (!neighbor || closedSet[nx][ny])
                        continue;

                    float movementCost = neighbor->getMovementDificulty();

                    float tentativeG = current.gCost + movementCost;

                    // Do not consider cells that exceed the movement budget.
                    if (tentativeG > movementValue)
                        continue;

                    if (tentativeG < gCosts[nx][ny])
                    {
                        gCosts[nx][ny] = tentativeG;

#if DEBUGPAINT == 1
                        parents[nx][ny] = { x, y };
#endif

                        Node next{};
                        next.cell = neighbor;
                        next.x = nx;
                        next.y = ny;
                        next.gCost = tentativeG;
                        next.hCost = heuristic(nx, ny, endX, endY);

                        openSet.push(next);
                    }
                }
            }
        }
#if DEBUGPAINT == 1
        int pathX = -1;
        int pathY = -1;

        map->findCoordinates(returnValue, &pathX, &pathY);

        while (pathX != -1 && pathY != -1)
        {
            map->cells[pathX][pathY]->debug = 2;

            auto parent = parents[pathX][pathY];

            pathX = parent.first;
            pathY = parent.second;
        }
#endif
    }

    return returnValue;
}

Astar::Astar()
{
}

Astar::~Astar()
{
}