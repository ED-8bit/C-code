#pragma once
#include "WORLD.h"
#include "STRUCTS.h"


extern int ENTs;
enum AI_type { None };

class ENTITY
{
protected:
	int ID;
	std::string Name;
public:
	ENTITY(std::string name);
	~ENTITY();

	void setName(std::string NewName) { Name = NewName; } // Устанавливает имя сущности

	int getID() const { return ID; } // Возвращает ID сущности
	std::string getName() const { return Name; } // Возвращает имя сущности

};
class CHARACTER : public ENTITY
{
protected:
	int HP;
	int DMG;
	int Size;
	dir FACE = south;
	LEVEL& Map;
	point_double Pos;
	AI_type AI = None;
public:
	CHARACTER(LEVEL& map, point_double pos, std::string name, int size, int hp = 10, int dmg = 0, AI_type ai = None);
	~CHARACTER();

	void setHP(int NewHP) { HP = NewHP; } // Устанавливает уровень здоровья сущности
	void setDMG(int NewDMG) { DMG = NewDMG; } // Устанавливает урон, который наносит сущность
	void setSize(int NewSize) { Size = NewSize; } // Устанавливает размер сущности
	void setMAP(LEVEL& NewMap) { Map = NewMap; } // Устанавливает уровень на котором, находится сущность
	void setFacing(dir NewFACE) { FACE = NewFACE; } // Устанавливает направление сущности
	void setPos(point_double NewPos); // Устанавливает новые координаты сущности
	void setAI(AI_type NewAI) { AI = NewAI; } // Устанавливает статус ИИ

	int getHP() const { return HP; } // Возвращает уровень здоровья сущности
	int getDMG() const { return DMG; } // Возвращает урон, который наносит сущность
	int getSize() const { return Size; } // Возвращает размер сущности
	LEVEL& getMAP() const { return Map; } // Возвращает уровень на котором, находится сущность
	dir getFacing() const { return FACE; } // Возвращает направление сущности
	point_double getPos() const { return Pos; } // Возвращает новые координаты сущности
	AI_type getAI() const { return AI; } // Возвращает статус ИИ
	
	bool isALive() const; // Проверяет жива ли сущность
	virtual void move(double step, double angle); // Передвижение в заданном направлении
	void takeDamage(int dmg); // Наносит урон текущей сущности
	void giveDamage(CHARACTER& enemy); // Наносит урон выбранной сущности от текущей
};

class PLAYER : public CHARACTER
{
protected:

public:
	PLAYER(LEVEL& game, point_double pos, std::string name, int size, int hp = 100, int dmg = 100, AI_type ai = None);
	PLAYER(LEVEL& game, point_int pos, std::string name, int size, int hp = 100, int dmg = 100, AI_type ai = None);

	bool damage_sub_on_facing();

	~PLAYER();
};