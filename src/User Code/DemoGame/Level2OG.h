//Level2.h
//MM 2026

#ifndef _Level2
#define _Level2

#include "../../TitanEngine Files/Scene/Scene.h"

//inanimate
class BattleFloor;
class Cube;
class HUD;
class Diamond;
class LifeBeacon;
class EnemyManager;

//animate
class Tank;
class SkullEnemy;
class Crusher;
class UFO;
class BulletPool;

class Level2OG : public Scene
{
public:
	Level2OG() = default;
	Level2OG(const Level2OG&) = delete; //none for now
	Level2OG& operator=(const Level2OG&) = delete;
	~Level2OG() = default;

	void setSkullPos();
	void setDiamondPos();

private:
	Tank* pTank = nullptr;
	BattleFloor* pFloor = nullptr;
	BattleFloor* pFloor2 = nullptr;
	Cube* pC1 = nullptr;
	Cube* pC2 = nullptr;
	Cube* pC3 = nullptr;
	Cube* pC4 = nullptr;
	UFO* pUFO = nullptr;
	UFO* pUFO2 = nullptr;
	Crusher* pCrusher = nullptr;
	SkullEnemy* pSkull = nullptr;
	SkullEnemy* pSkull2 = nullptr;
	SkullEnemy* pSkull3 = nullptr;
	EnemyManager* pEnemyManager = nullptr;
	HUD* tempHUD = nullptr;
	Diamond* pDiamond = nullptr;
	BulletPool* pBPool = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _Level2