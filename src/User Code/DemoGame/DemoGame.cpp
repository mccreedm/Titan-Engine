//DemoGame.cpp
//MM 2026

#include "DemoGame.h"
#include <cmath>

//inanimate
#include "BattleFloor.h"
#include "Cube.h"
#include "./HUD/HUD.h"
#include "./Diamond/Diamond.h"
#include "LifeBeacon.h"
#include "../Level1/EnemyManager.h"
#include "../../TitanEngine Files/Audio Library/AudioManager.h"

//animate
#include "Tank.h"
#include "UFO.h"
#include "SkullEnemy/SkullEnemy.h"

#include "Bullet/BulletPool.h"
#include "Bullet/Bullet.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/DebugTools/ScreenLog.h"

void DemoGame::Initialize()
{
	pFloor = new BattleFloor();
	pTank = new Tank();

	float halfDist = 200.0f;
	float wallHeight = 50.0f;
	float wallDensity = 25.0f;

	pC1 = new Cube();
	pC1->setScale(wallDensity, wallHeight, halfDist * 2);
	pC1->setPos(0.0f, 0.0f, halfDist);
	pC1->setRotY(3.14159265358f / 2.0f);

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
	pSkull = new SkullEnemy();
	//pSkull2 = new SkullEnemy();
	//pSkull3 = new SkullEnemy();
	pEnemyManager = new EnemyManager();
	pEnemyManager->setSkullCount(1);
	pSkull->setEM(pEnemyManager);
	//pSkull2->setSM(skullManager);
	//pSkull3->setSM(skullManager);

	pDiamond = new Diamond();

	ScreenLog::Add("DevStats: ");
	ScreenLog::Add("11111");

	pBeacon = new LifeBeacon();
	pBeacon->setUFO(pUFO);
	pDiamond->setPos(-25.0f, -5.0f, -25.0f);
	pBeacon->setDiamond(pDiamond);

	tempHUD = new HUD();
	backgroundMusic = AudioManager::GetMusic("BackgroundMusic");
	backgroundMusic->ChangeVolume(0.10f);
	//backgroundMusic->setFadeInTime(5.0f);
	backgroundMusic->Play();

	pTank->SetHUD(tempHUD);
	pBPool = new BulletPool();
	pTank->setBPool(pBPool);
	pBPool->setHUDPtr(tempHUD);

	SetCollisionPair<Tank, Cube>();
	SetCollisionPair<Tank, LifeBeacon>();
	SetCollisionPair<Tank, SkullEnemy>();
	SetCollisionPair<Tank, Diamond>();
	SetCollisionPair<Bullet, SkullEnemy>();
	SetCollisionSelf<Cube>();
	SetCollisionSelf<SkullEnemy>();

	//setSkullPos();

}

void DemoGame::setSkullPos()
{
	//pSkull2->setPos(20.0f, 10.0f, 50.0f);
	//pSkull3->setPos(-20.0f, 10.0f, 70.0f);
}

void DemoGame::SceneEnd()
{
	delete pFloor;
	delete pTank;
	delete pUFO;
	delete pSkull;
	//delete pSkull2;
	//delete pSkull3;
	delete pEnemyManager;
	delete pC1;
	delete pC2;
	delete pC3;
	delete pC4;
	delete pDiamond;
	delete tempHUD;
	delete pBPool;
	delete pBeacon;
	backgroundMusic->Stop();
	delete backgroundMusic;
}