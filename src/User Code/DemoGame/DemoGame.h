//DemoGame.h
//MM 2026

#ifndef _DemoGame
#define _DemoGame

#include "../../TitanEngine Files/Scene/Scene.h"

//inanimate
class BattleFloor;
class Cube;
class HUD;
class Diamond;
class LifeBeacon;
class EnemyManager;
class Music;

//animate
class Tank;
class SkullEnemy;
class UFO;
class BulletPool;

class DemoGame : public Scene
{
public:
	DemoGame() = default;
	DemoGame(const DemoGame&) = delete; //none for now
	DemoGame& operator=(const DemoGame&) = delete;
	~DemoGame() = default;

	void setSkullPos();

private:
	Tank* pTank = nullptr;
	BattleFloor* pFloor = nullptr;
	Cube* pC1 = nullptr;
	Cube* pC2 = nullptr;
	Cube* pC3 = nullptr;
	Cube* pC4 = nullptr;
	UFO* pUFO = nullptr;
	LifeBeacon* pBeacon = nullptr;

	SkullEnemy* pSkull = nullptr;
	//SkullEnemy* pSkull2 = nullptr;
	//SkullEnemy* pSkull3 = nullptr;
	EnemyManager* pEnemyManager = nullptr;

	HUD* tempHUD = nullptr;
	Diamond* pDiamond = nullptr;
	BulletPool* pBPool = nullptr;
	Music* backgroundMusic = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _DemoGame