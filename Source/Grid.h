#pragma once

#include <vector>
#include <iostream>
#include "Animal.h"

const int WIDTH = 40;
const int HEIGHT = 20;

struct EntityHandle
{
	CellType type = CellType::EMPTY;
	Animal* ptr = nullptr;
};

class LookupGrid {
    std::vector<EntityHandle> cells;
public:
    LookupGrid() { cells.resize(WIDTH * HEIGHT); }

    void clear() 
    {
        EntityHandle emptyHandle;
        emptyHandle.type = CellType::EMPTY;
        emptyHandle.ptr = nullptr;
        std::fill(cells.begin(), cells.end(), emptyHandle);
    }

    EntityHandle& at(int x, int y) 
    {
        int wx = ((x % WIDTH) + WIDTH) % WIDTH;
        int wy = ((y % HEIGHT) + HEIGHT) % HEIGHT;
        return cells[wy * WIDTH + wx];
    }
};