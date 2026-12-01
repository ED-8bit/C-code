#include "WORLD.h"
#include <iostream>
#include <vector>
#include <random>
using namespace std;

tile::tile(){}
tile::~tile(){}
void tile::setSubject(std::unique_ptr<SUBJECT> s) { subject = std::move(s); }
void tile::setFloor(std::unique_ptr<FLOOR> f) { floor = std::move(f); }
SUBJECT* tile::getSubject() const { return subject.get(); }
FLOOR* tile::getFloor() const { return floor.get(); }
bool tile::DamageToSubject(int dmg) {
	if (!getSubject())
		return false;
	else
	{
		getSubject()->DecreaseToughness(dmg);
		return true;
	}

}


LEVEL::LEVEL(string n) : Name(n)
{
	cout << "LEVEL" << ID << ": " << Name << "CREATED\n";
}
LEVEL::~LEVEL()
{
	cout << "LEVEL" << ID << ": " << Name << "DELETED\n";
}
int LEVEL::getID() { return ID; } 
void LEVEL::setName(std::string NewName) { Name = NewName; }
string LEVEL::getName() { return Name; }
vector<vector<tile>>& LEVEL::getGrid() { return Grid; }
size_t LEVEL::getSize() { return Size; }
point_int LEVEL::getSpawn() { return Spawn; }
point_int LEVEL::getExit() { return Exit; }
bool LEVEL::DamageSubject(point_int sub, int dmg)
{
	return Grid[sub.x][sub.y].DamageToSubject(dmg);
}
bool LEVEL::outBorder(point_int dot) {
	return !(dot.x >= 0 || dot.x <int(Size) || dot.y >= 0 || dot.y < int(Size));
}
bool LEVEL::onBorder(point_int dot) {
	return ((dot.x == 0 || dot.x == int(Size) - 1) && (dot.y == 0 || dot.y == int(Size) - 1));
}
bool LEVEL::outBorder(point_double dot) {
	int x = static_cast<int>(std::ceil(dot.x));
	int y = static_cast<int>(std::ceil(dot.y));
	return !(x >= 0.0 || x < int(Size) || y >= 0.0 || y < int(Size));
}
bool LEVEL::onBorder(point_double dot) {
	int x = static_cast<int>(std::ceil(dot.x));
	int y = static_cast<int>(std::ceil(dot.y));
	return ((x == 0.0 || x == int(Size) - 1) && (y == 0.0 || y == int(Size) - 1));
}


GEN_LEVEL::GEN_LEVEL(string n, int seed, size_t size) : LEVEL(n), Seed(seed) { Size = size; }
GEN_LEVEL::~GEN_LEVEL(){}
int GEN_LEVEL::getSeed() { return Seed; }


LEVEL_CAVE::LEVEL_CAVE(string n, CA_gen_settings set, size_t size): GEN_LEVEL(n, set.seed, size), CA_GEN(Grid, set.seed, size, LEVEL::Spawn, LEVEL::Exit) 
{
	ID = ++MAPs;

	Grid.resize(CA_GEN::Size, vector<tile>(CA_GEN::Size, tile())); // пусты
	GridInit();
	FillBySeed(set.initial_population_percent);
	for (int i = 0; i < set.iterations; i++)
	{
		Iteration(set.required_neighbors);
	}
	WallExpansion(set.wall_level);
	DeleteSmallAreas(set.area_minzone);
	for (int i = 0; i < set.debris_destruction_level; i++)
	{
		DestroyDebris();
	}
	for (int i = 0; i < set.aliasing_level; i++)
	{
		Antialiasing();
	}
	SetOre(set.ore_richness_level, true);
	SetSpawn(2);
	SetExit(2);

	cout << "CAVE " << ID << ": " << Name << " with SEED: " << CA_GEN::Seed << " GENERATED\n";
}
LEVEL_CAVE::~LEVEL_CAVE()
{
	cout << "CAVE " << ID << ": " << Name << " with SEED: " << CA_GEN::Seed << " DELETED\n";
}

LEVEL_GENERAL::LEVEL_GENERAL(string n = "", size_t size) {
	cout << "Создание глобального уровня\n";
}
LEVEL_GENERAL::~LEVEL_GENERAL() {

}