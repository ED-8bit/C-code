#pragma once
#include <vector>
#include <string>
#include <memory>
#include "STRUCTS.h"
#include "OBJECTS.h"
#include "GENERATORS.h"
extern int MAPs;

class tile
{
private:
	unique_ptr<SUBJECT> subject;
	unique_ptr<FLOOR> floor;
public:
	tile();
	~tile();
	
	void setSubject(std::unique_ptr<SUBJECT> s); // Установливает новый объект в тайл
	void setFloor(std::unique_ptr<FLOOR> f); // Устанавливает новую поверхность в тайл
	SUBJECT* getSubject() const; // Возвращает указатель на объект из тайла
	FLOOR* getFloor() const; // Возвращает указатель на поверхность из тайла

	bool DamageToSubject(int dmg); // Возвращает результат действия. Наносит урон объекту тайла. Удаляет его когда прочность достигает нуля
};

class LEVEL
{
protected:
	int ID;
	std::string Name;
	std::vector<std::vector<tile>> Grid;
	std::size_t Size;
	point_int Spawn;
	point_int Exit;

public:
	LEVEL(std::string n = ""); 
	~LEVEL();

	int getID(); // Возвращает ID уровня
	void setName(std::string NewName); // Устанавливает имя уровня
	std::string getName(); // Возвращает имя уровня
	std::vector<std::vector<tile>>& getGrid(); // Возвращает сетку уровня
	std::size_t getSize(); // Возвращает размер сетки уровня
	point_int getSpawn(); // Возвращает точку появления на уровне
	point_int getExit(); // Возвращает точку выхода с уровня

	
	bool outBorder(point_int dot);
	bool onBorder(point_int dot);
	bool outBorder(point_double dot);
	bool onBorder(point_double dot);
	bool DamageSubject(point_int sub, int dmg); // Возвращает результат действия. Наносит урон объекту уровня в указанном тайле
	
};
class GEN_LEVEL: public LEVEL
{
	int Seed;

public:
	GEN_LEVEL(std::string n = "", int seed = 23, std::size_t size = 64);
	~GEN_LEVEL();

	int getSeed(); // Возвращает зерно уровня

};
class LEVEL_GENERAL :GEN_LEVEL
{

public:
	LEVEL_GENERAL(std::string n = "", size_t size);
	~LEVEL_GENERAL();
};
class LEVEL_CAVE: public GEN_LEVEL, public CA_GEN
{
public:
	LEVEL_CAVE(std::string n = "", CA_gen_settings set, size_t size);
	~LEVEL_CAVE();
};

