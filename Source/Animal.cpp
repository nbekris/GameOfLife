#include "Animal.h"
#include "AnimalTraits.h"
#include "Grid.h"
#include "utility"

#include <vector>

Bear::Bear(int sx, int sy) 
	: Animal(CellType::BEAR, sx, sy, 20, 1, 2, 200)
{
	maxEnergy = 200;
}

void Bear::Age()
{
	this->age++;
}

void Bear::Move(LookupGrid& grid)
{
    int dirs[4][2] = { {0,-1}, {0,1}, {-1,0}, {1,0} };
    std::vector<std::pair<int, int>> food;
    std::vector<std::pair<int, int>> empty;

    for (auto& d : dirs) 
    {
        int nx = x + d[0];
        int ny = y + d[1];

        CellType t = grid.at(nx, ny).type;
        if (t == CellType::DEER)
        {
            food.push_back({ nx, ny });
        }
        else if (t == CellType::EMPTY || t == CellType::GRASS)
        {
             empty.push_back({ nx, ny });
        }

    }

    if (!food.empty()) 
    {
        int idx = rand() % food.size();
        wrapMove(food[idx].first - x, food[idx].second - y, 40, 20);

        EntityHandle& cell = grid.at(x, y);
        if (cell.ptr) cell.ptr->active = false;
        energy += 100;
    }
    else if (!empty.empty()) 
    {
        int idx = rand() % empty.size();
        wrapMove(empty[idx].first - x, empty[idx].second - y, 40, 20);
    }
}

Deer::Deer(int sx, int sy)
	: Animal(CellType::DEER, sx, sy, 10, 4, 5, 30)
{
	maxEnergy = 20;
}

void Deer::Age() 
{
	this->age++;
}

void Deer::Move(LookupGrid& grid)
{
    int dirs[4][2] = { {0,-1}, {0,1}, {-1,0}, {1,0} };
    std::vector<std::pair<int, int>> food;
    std::vector<std::pair<int, int>> empty;

    for (auto& d : dirs) 
    {
        int nx = x + d[0];
        int ny = y + d[1];

        CellType t = grid.at(nx, ny).type;
        if (t == CellType::GRASS) food.push_back({ nx, ny });
        else if (t == CellType::EMPTY) empty.push_back({ nx, ny });
    }

    if (!food.empty()) 
    {
        int idx = rand() % food.size();
        int dx = food[idx].first - x;
        int dy = food[idx].second - y;
        wrapMove(dx, dy, 40, 20);

        EntityHandle& cell = grid.at(x, y);
        if (cell.ptr) cell.ptr->active = false;
        energy += 5;
    }
    else if (!empty.empty()) 
    {
        int idx = rand() % empty.size();
        int dx = empty[idx].first - x;
        int dy = empty[idx].second - y;
        wrapMove(dx, dy, 40, 20);
    }
}

Grass::Grass(int sx, int sy)
	: Animal(CellType::GRASS, sx, sy, 0, 0, 20, 500)
{
}

void Grass::Age()
{
    age++;
}

void Grass::Move(LookupGrid& grid)
{
}