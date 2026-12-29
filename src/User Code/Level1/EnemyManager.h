//EnemyManager
//MM 2026

#ifndef _EnemyManager
#define _EnemyManager

//includes
#include "../../TitanEngine Files/Titan.h"
#include <list>

class SkullEnemy;
class EnemyManager
{
public:
	EnemyManager() = default;
	EnemyManager(const EnemyManager&) = delete; //none for now
	EnemyManager& operator=(const EnemyManager&) = delete;
	~EnemyManager() = default;

	void setLevel2() { isLevelTwo = true; }

	void removeSkull();
	void setSkullCount(int _sk) { skullCount = _sk; }

	void removeDog();
	void setDogCount(int _dc) { dogCount = _dc; }

	void checkLevelStatus();

private:
	int isLevelTwo = false;
	int skullCount = 0;
	int dogCount = 0;
};
#endif _EnemyManager