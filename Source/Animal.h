#pragma once
#include "iostream"
#include "utility"

enum class CellType { EMPTY, GRASS, DEER, BEAR};

class LookupGrid;

class Animal 
{
public:
	CellType type;
	int x, y;
	int age = 0;
	int energy;
	bool active = true;

	int maxEnergy;
	int maxAge;
	int moveCost;
	int reproAge;

	Animal(CellType _t, int sx, int sy, int _startEnergy, int _cost, int _age, int _maxAge)
		: type(_t), x(sx), y(sy), energy(_startEnergy), 
		moveCost(_cost), reproAge(_age), maxAge(_maxAge)
	{
		maxEnergy = 0;
	}

	virtual ~Animal() 
	{
	}

	void wrapMove(int dx, int dy, int width, int height)
	{
		x = ((x + dx) % width + width) % width;
		y = ((y + dy) % height + height) % height;
	}

	virtual void Live()
	{
		Age();
		energy -= moveCost;
		if (energy <= 0 || age > maxAge)
		{
			active = false;
		}
	}

	virtual bool Reproduce()
	{
		if (age > reproAge && energy > (maxEnergy / 2))
		{
			// 1 in 8 chance to reproduce
			return (rand() % 8 == 0);
		}

		return false;
	}

	virtual void Age() = 0;
	virtual void Move(LookupGrid& grid) = 0;
};

class Bear : public Animal
{
public:
	Bear(int sx, int sy);
	void Age() override;
	void Move(LookupGrid& grid) override;
};

class Deer : public Animal 
{
public:
	Deer(int sx, int sy);
	void Age() override;
	void Move(LookupGrid& grid) override;
};

class Grass : public Animal
{
public:
	Grass(int sx, int sy);
	void Age() override;
	void Move(LookupGrid& grid) override;
};
