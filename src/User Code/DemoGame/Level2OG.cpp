//Level2.cpp
//MM 2026

#include "Level2OG.h"
#include <cmath>

//inanimate
#include "BattleFloor.h"
#include "Cube.h"
#include "./HUD/HUD.h"
#include "./Diamond/Diamond.h"
#include "LifeBeacon.h"
#include "../Level1/EnemyManager.h"

#include "../../TitanEngine Files/TerrainClass/TerrainClass.h"

//animate
#include "Tank.h"
#include "UFO.h"
#include "SkullEnemy/SkullEnemy.h"
#include "Crusher.h"

#include "Bullet/BulletPool.h"
#include "Bullet/Bullet.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/DebugTools/ScreenLog.h"
#include "../../TitanEngine Files/Titan.h"

void Level2OG::Initialize()
{
	Titan::setClearColor(0.8f, 0.4f, 0.4f, 1.0f);
	pFloor = new BattleFloor();
	pTank = new Tank();

	float halfDist = 100.0f;
	float wallHeight = 50.0f;
	float wallDensity = 25.0f;

	pC1 = new Cube();
	pC1->setScale(wallDensity, wallHeight, halfDist * 2);
	pC1->setPos(0.0f, -20.0f, halfDist * 2);
	//pC1->setRotY(3.14159265358f / 2.0f);

	pC2 = new Cube();
	pC2->setScale(wallDensity, wallHeight, halfDist * 2);
	pC2->setPos(0.0f, 0.0f, -halfDist);
	pC2->setRotY(3.14159265358f / 2.0f);

	pC3 = new Cube();
	pC3->setScale(wallDensity, wallHeight, halfDist * 2);
	pC3->setPos(halfDist, 0.0f, 0.0f);
	//pC3->setRotY(3.14159265358f / 2.0f);

	pC4 = new Cube();
	pC4->setScale(wallDensity, wallHeight, halfDist * 2);
	pC4->setPos(-halfDist, 0.0f, 0.0f);
	//pC4->setRotY(3.14159265358f / 2.0f);

	pUFO = new UFO();
	pUFO2 = new UFO();
	pUFO2->setRotRadius(50.0f);
	pUFO2->setRotSpeed(-0.08f);
	pSkull = new SkullEnemy();
	pSkull2 = new SkullEnemy();
	pSkull3 = new SkullEnemy();
	pEnemyManager = new EnemyManager();
	pEnemyManager->setSkullCount(3);
	pSkull->setEM(pEnemyManager);
	pSkull2->setEM(pEnemyManager);
	pSkull3->setEM(pEnemyManager);
	pDiamond = new Diamond();
	pCrusher = new Crusher();

	//ScreenLog::Add("DevStats: ");

	pDiamond->setPos(0.0f, 5.0f, 220.0f);
	//pBeacon2->setDiamond(pDiamond);

	tempHUD = new HUD();

	pTank->SetHUD(tempHUD);
	pBPool = new BulletPool();
	pTank->setBPool(pBPool);
	pBPool->setHUDPtr(tempHUD);

	SetCollisionPair<Tank, Cube>();
	SetCollisionPair<Tank, LifeBeacon>();
	SetCollisionPair<Tank, SkullEnemy>();
	SetCollisionPair<Tank, Crusher>();
	SetCollisionPair<Tank, Diamond>();
	SetCollisionPair<Bullet, SkullEnemy>();
	SetCollisionSelf<Cube>();

	setSkullPos();

}

void Level2OG::setSkullPos()
{
	pSkull->setPos(20.0f, 10.0f, 125.0f);
	pSkull2->setPos(20.0f, 10.0f, 175.0f);
	pSkull3->setPos(-20.0f, 10.0f, 200.0f);
}

void Level2OG::SceneEnd()
{
	delete pFloor;
	delete pTank;
	delete pUFO;
	delete pUFO2;
	delete pSkull;
	delete pSkull2;
	delete pSkull3;
	delete pEnemyManager;
	delete pC1;
	delete pC2;
	delete pC3;
	delete pC4;
	delete pDiamond;
	delete tempHUD;
	delete pBPool;
	delete pCrusher;
}