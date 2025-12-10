#include <vector>
#include <algorithm>
#include <thread>
#include <chrono>

#include "Animal.h"
#include "Grid.h"
#include "AnimalTraits.h"

int gridWidth = 40;
int gridHeight = 20;
int timer = 0;

class Ecosystem {
public:
    LookupGrid grid;

    // Separate vectors prevent object slicing
    std::vector<Deer> deer;
    std::vector<Bear> bears;
    std::vector<Grass> grass;

    std::vector<Deer> babyDeer;
    std::vector<Bear> babyBears;

    void Init() {
        for (int i = 0; i < 30; ++i) 
        {
            deer.emplace_back(rand() % gridWidth, rand() % gridHeight);
        }
            

        for (int i = 0; i < 15; ++i)
        {
            bears.emplace_back(rand() % gridWidth, rand() % gridHeight);
        }


        // Grow the Grass on entire grid
        for (int y = 0; y < gridHeight; y++) 
        {
            for (int x = 0; x < gridWidth; x++) 
            {
                grass.emplace_back(x, y);
            }
        }
    }

    template <typename T>
    void UpdateSpecies(std::vector<T>& population, std::vector<T>& babies)
    {
        for (auto& animal : population) 
        {
            animal.Live();
            if (!animal.active) continue;

            animal.Move(grid);

            if (animal.Reproduce()) 
            {
                animal.energy /= 2;
                babies.emplace_back(animal.x, animal.y);
            }
        }
    }

    void Update()
    {
        grid.clear();

        for (auto& gridGrass : grass)   if (gridGrass.active) grid.at(gridGrass.x, gridGrass.y) = { CellType::GRASS, &gridGrass };
        for (auto& gridDeer : deer) if (gridDeer.active) grid.at(gridDeer.x, gridDeer.y) = { CellType::DEER, &gridDeer };
        for (auto& gridBear : bears)   if (gridBear.active) grid.at(gridBear.x, gridBear.y) = { CellType::BEAR, &gridBear };

        UpdateSpecies<Deer>(deer, babyDeer);
        UpdateSpecies<Bear>(bears, babyBears);

        int growthAttempts = (gridWidth * gridHeight) * 0.05; // 5% of map per frame

        for (int i = 0; i < growthAttempts; i++) {
            int rx = rand() % gridWidth;
            int ry = rand() % gridHeight;
            if (grid.at(rx, ry).type != CellType::GRASS) {
                grass.emplace_back(rx, ry);
            }
        }

        // Cleanup
        auto isDead = [](const Animal& a) { return !a.active; };
        deer.erase(std::remove_if(deer.begin(), deer.end(), isDead), deer.end());
        bears.erase(std::remove_if(bears.begin(), bears.end(), isDead), bears.end());
        grass.erase(std::remove_if(grass.begin(), grass.end(), isDead), grass.end());

        if (!babyDeer.empty()) 
        {
            deer.insert(deer.end(), babyDeer.begin(), babyDeer.end());
            babyDeer.clear();
        }

        if (!babyBears.empty()) 
        {
            bears.insert(bears.end(), babyBears.begin(), babyBears.end());
            babyBears.clear();
        }
    }

    void Draw()
    {
        timer++;
        std::cout << "\x1b[H";
        for (int y = 0; y < gridHeight; y++) 
        {
            for (int x = 0; x < gridWidth; x++) 
            {
                CellType t = grid.at(x, y).type;
                if (t == CellType::EMPTY) std::cout << "_";
                else if (t == CellType::GRASS) std::cout << "\x1b[32m,\x1b[0m";
                else if (t == CellType::DEER) std::cout << "\x1b[33mD\x1b[0m";
                else if (t == CellType::BEAR) std::cout << "\x1b[31mB\x1b[0m";
            }
            std::cout << "\n";
        }
        std::cout << "Game Current Step Count: " << timer;
    }
};