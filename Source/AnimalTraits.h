#pragma once

#include "Animal.h" 

template<typename T>
struct Traits;

template<>
struct Traits<Deer> {
    static const CellType prey = CellType::GRASS;
    static const int moveCost = 1;
    static const int energyGain = 5;
};

template<>
struct Traits<Bear> {
    static const CellType prey = CellType::DEER;
    static const int moveCost = 1;
    static const int energyGain = 15;
};