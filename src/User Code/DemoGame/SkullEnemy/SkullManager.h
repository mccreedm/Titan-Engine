//SkullManager
//MM 2026

#ifndef _SkullManager
#define _SkullManager

//includes
#include "../../../TitanEngine Files/Titan.h"
#include <list>

class SkullEnemy;
class SkullManager
{
public:
	SkullManager() = default;
	SkullManager(const SkullManager&) = delete; //none for now
	SkullManager& operator=(const SkullManager&) = delete;
	~SkullManager() = default;

	void removeSkull();
	void setSkullCount(int _sk) { skullCount = _sk; }

	void removeDog();
	void setDogCount(int _dc) { dogCount = _dc; }

	void checkLevelStatus();

private:
	int skullCount = 0;
	int dogCount = 0;
};
#endif _SkullManager