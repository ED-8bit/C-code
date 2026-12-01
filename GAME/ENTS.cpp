#include <iostream>
#include "WORLD.h"
#include "STRUCTS.h"
#include "ENTS.h"
#include <vector>


using namespace std;

ENTITY::ENTITY(string name) : Name(name)
{
	ID = ++ENTs;
	//cout << "ENTITY: " << Name << " CREATED\n";
}
ENTITY::~ENTITY()
{
	//cout << "ENTITY: " << Name << " DELETED\n";
}

CHARACTER::CHARACTER(LEVEL& game, point_double pos, string name, int size, int hp, int dmg, AI_type ai) : 
	ENTITY(name), Map(game), Pos(pos), Size(size), HP(hp), DMG(dmg), AI(ai)
{
	// cout << "CHARACTER: " << Name << " CREATED\n";
}
CHARACTER::~CHARACTER()
{
	// cout << "CHARACTER: " << Name << " DELETED\n";
}

void CHARACTER::setPos(point_double NewPos)
{
	if (!getMAP().outBorder(NewPos))
	{
		Pos = NewPos;
	}
}

bool CHARACTER::isALive() const
{
	return HP > 0;
}
void CHARACTER::move(double step, double angle)
{
	if (!isALive())
		return;
	point_double newDot = Pos.NewPoint(step, angle);
	


}
void CHARACTER::takeDamage(int dmg)
{
	if (dmg < 0)
		return;
	HP -= dmg;
	if (HP < 0)
		HP = 0;
}
void CHARACTER::giveDamage(CHARACTER& enemy)
{
	if ((DMG < 0) || (!isALive()))
		return;
	else
		enemy.takeDamage(DMG);
}

PLAYER::PLAYER(LEVEL& game, point_double pos, string name, int size, int hp, int dmg, AI_type ai) : CHARACTER(game, pos, name, size, hp, dmg, ai)
{
	cout << "PLAYER: " << Name << " CREATED\n";
}
PLAYER::PLAYER(LEVEL& game, point_int pos, string name, int size, int hp, int dmg, AI_type ai) : CHARACTER(game, { double(pos.x) + 0.5, double(pos.y) + 0.5 }, name, size, hp, dmg, ai)
{
	cout << "PLAYER: " << Name << " CREATED\n";
}
PLAYER::~PLAYER()
{
	cout << "PLAYER: " << Name << " DELETED\n";
}

void PLAYER::moveold(dir dir, int TILE_SIZE) 
{
	if (!isALive())
		return;
	double newX = Pos.x;
	double newY = Pos.y;
	double mapSize = double(getMAP().getSize());
	double step = 0.04;
	double block = double(getSize()) / double(TILE_SIZE) / 2;
	switch (dir)
	{
	case north_east:
		FACE = north_east;   //                           ':                                                            :'
		newY = (Pos.y > 0 && (!Map.getGrid()[int(newX - block)][int(Pos.y - block - step)].getSubject().getType()) && (!Map.getGrid()[int(newX + block)][int(Pos.y - block - step)].getSubject().getType()))
			? Pos.y - step : Pos.y;
		newX = (Pos.x < mapSize - 1 && (!Map.getGrid()[int(Pos.x + block + step)][int(newY - block)].getSubject().getType()) && (!Map.getGrid()[int(Pos.x + block + step)][int(newY + block)].getSubject().getType()))
			? Pos.x + step : Pos.x;
		break;
	case north_west:
		FACE = north_west;
		newY = (Pos.y > 0 && (!Map.getGrid()[int(newX - block)][int(Pos.y - block - step)].getSubject().getType()) && (!Map.getGrid()[int(newX + block)][int(Pos.y - block - step)].getSubject().getType()))
			? Pos.y - step : Pos.y;
		newX = (Pos.x > 0 && (!Map.getGrid()[int(Pos.x - block - step)][int(newY - block)].getSubject().getType()) && (!Map.getGrid()[int(Pos.x - block - step)][int(newY + block)].getSubject().getType()))
			? Pos.x - step : Pos.x;
		break;
	case south_east:
		FACE = south_east;
		newY = (Pos.y < mapSize - 1 && (!Map.getGrid()[int(newX - block)][int(Pos.y + block + step)].getSubject().getType()) && (!Map.getGrid()[int(newX + block)][int(Pos.y + block + step)].getSubject().getType()))
			? Pos.y + step : Pos.y;
		newX = (Pos.x < mapSize - 1 && (!Map.getGrid()[int(Pos.x + block + step)][int(newY - block)].getSubject().getType()) && (!Map.getGrid()[int(Pos.x + block + step)][int(newY + block)].getSubject().getType()))
			? Pos.x + step : Pos.x;
		break;
	case south_west:
		newY = (Pos.y < mapSize - 1 && (!Map.getGrid()[int(newX - block)][int(Pos.y + block + step)].getSubject().getType()) && (!Map.getGrid()[int(newX + block)][int(Pos.y + block + step)].getSubject().getType()))
			? Pos.y + step : Pos.y;
		newX = (Pos.x > 0 && (!Map.getGrid()[int(Pos.x - block - step)][int(newY - block)].getSubject().getType()) && (!Map.getGrid()[int(Pos.x - block - step)][int(newY + block)].getSubject().getType()))
			? Pos.x - step : Pos.x;
		break;
	case south:
		FACE = south;    //                                       ;:                                                            :;
		newY = (Pos.y < mapSize - 1 && (!Map.getGrid()[int(newX - block)][int(Pos.y + block + step)].getSubject().getType()) && (!Map.getGrid()[int(newX + block)][int(Pos.y + block + step)].getSubject().getType()))
			? Pos.y + step : Pos.y;
		break;
	case north:
		FACE = north;   //                           ':                                                            :'
		newY = (Pos.y > 0 && (!Map.getGrid()[int(newX - block)][int(Pos.y - block - step)].getSubject().getType()) && (!Map.getGrid()[int(newX + block)][int(Pos.y - block - step)].getSubject().getType()))
			? Pos.y - step : Pos.y;
		break;
	case east:
		FACE = east;   //                            :'                                                            :;
		newX = (Pos.x < mapSize - 1 && (!Map.getGrid()[int(Pos.x + block + step)][int(newY - block)].getSubject().getType()) && (!Map.getGrid()[int(Pos.x + block + step)][int(newY + block)].getSubject().getType()))
			? Pos.x + step : Pos.x;
		break;
	case west:
		FACE = west;   //                            ':                                                            ;:
		newX = (Pos.x > 0 && (!Map.getGrid()[int(Pos.x - block - step)][int(newY - block)].getSubject().getType()) && (!Map.getGrid()[int(Pos.x - block - step)][int(newY + block)].getSubject().getType()))
			? Pos.x - step : Pos.x;
		break;
	}

	if (newX != Pos.x || newY != Pos.y) {
		Pos.x = newX;
		Pos.y = newY;
		//cout << Name << " MOVED to (" << Pos.x << ", " << Pos.y << ")" << endl;
	}
	else {
		//cout << Name << " cant be moved to ";
		//switch (dir)
		//{
		//case 0:
		//	cout << "NORTH\n";
		//	break;
		//case 1:
		//	cout << "SOUTH\n";
		//	break;
		//case 2:
		//	cout << "WEST\n";
		//	break;
		//case 3:
		//	cout << "EAST\n";
		//	break;
		//}
	}
}
bool PLAYER::damage_sub_on_facing()
{
	if (!isALive())
		return false;
	switch (FACE)
	{
	case south:
		return (Map.give_damage_to_sub({ int(Pos.x), int(Pos.y + 1) }, getDMG()));
		break;
	case north:
		return (Map.give_damage_to_sub({ int(Pos.x), int(Pos.y - 1) }, getDMG()));
		break;
	case east:
		return (Map.give_damage_to_sub({ int(Pos.x + 1), int(Pos.y) }, getDMG()));
		break;
	case west:
		return (Map.give_damage_to_sub({ int(Pos.x - 1), int(Pos.y) }, getDMG()));
		break;
	default:
		return false;
		break;
	}
}
