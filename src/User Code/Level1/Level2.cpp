//Level2.cpp
//MM 2026

#include "Level2.h"

//inanimate
#include "../DemoGame/Terrain/GrassTerrain.h"
#include "../DemoGame/Terrain/IceTerrain.h"
#include "../DemoGame/Terrain/LavaTerrain.h"
#include "../DemoGame/Terrain/NormalTerrain.h"
#include "../DemoGame/PowerUp/FirePowerUp.h"
#include "../DemoGame/PowerUp/ElectricPowerUp.h"
#include "../DemoGame/Bullet/BulletPool.h"
#include "../DemoGame/Bullet/Bullet.h"
#include "../DemoGame/IceBlock.h"
#include "../DemoGame/HUD/HUD.h"
#include "../DemoGame/SkullEnemy/SkullEnemy.h"
#include "DogEnemy.h"
#include "EnemyManager.h"
#include "../../TitanEngine Files/TerrainClass/TerrainClass.h"
#include "../../TitanEngine Files/TerrainClass/TerrainObjectManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Audio Library/AudioManager.h"

//animate
#include "../DemoGame/Tank.h"
#include "../DemoGame/UFO.h"

#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Titan.h"

void Level2::Initialize()
{
	pTank = new Tank();

	nTerrain = new NormalTerrain();
	lTerrain = new LavaTerrain();

	//ePowerUp = new ElectricPowerUp();

	pEnemyManager = new EnemyManager();
	pEnemyManager->setLevel2();

	pSkull = new SkullEnemy();
	pEnemyManager->setSkullCount(4);
	pSkull->setEM(pEnemyManager);
	pSkull->SetTankPtr(pTank);
	pSkull->setPos(150.0f, 4.0f, 55.0f);

	pSkull2 = new SkullEnemy();
	pSkull2->setEM(pEnemyManager);
	pSkull2->SetTankPtr(pTank);
	pSkull2->setPos(60.0f, 4.0f, -50.0f);

	pSkull3 = new SkullEnemy();
	pSkull3->setEM(pEnemyManager);
	pSkull3->SetTankPtr(pTank);
	pSkull3->setPos(95.0f, 4.0f, 80.0f);

	pSkull4 = new SkullEnemy();
	pSkull4->setEM(pEnemyManager);
	pSkull4->SetTankPtr(pTank);
	pSkull4->setPos(30.0f, 4.0f,-100.0f);

	pDog = new DogEnemy();
	pEnemyManager->setDogCount(2);
	pDog->setEM(pEnemyManager);
	pDog->SetTankPtr(pTank);
	pDog->setPos(50.0f, 3.0f, 50.0f);

	pDog2 = new DogEnemy();
	pDog2->setEM(pEnemyManager);
	pDog2->SetTankPtr(pTank);
	pDog2->setPos(70.0f, 3.0f, -30.0f);

	SetCollisionPair<Tank, FirePowerUp>();
	SetCollisionPair<Tank, ElectricPowerUp>();
	SetCollisionPair<Tank, GrassTerrain>();
	SetCollisionPair<Tank, NormalTerrain>();
	SetCollisionPair<Tank, IceTerrain>();
	SetCollisionPair<Tank, LavaTerrain>();
	SetCollisionPair<IceBlock, Bullet>();
	SetCollisionPair<IceBlock, Tank>();
	SetCollisionPair<SkullEnemy, Tank>();
	SetCollisionPair<SkullEnemy, Bullet>();
	SetCollisionPair<DogEnemy, Bullet>();
	SetCollisionPair<DogEnemy, Tank>();
	SetCollisionPair<Tank, Bullet>();
	SetCollisionTerrain<Tank>(pTerrain);

	nTerrain->Initialize();
	nTerrain->SetPos(Matrix(TRANS, 80, 0, 0));
	lTerrain->Initialize();
	lTerrain->SetPos(Matrix(TRANS, -120, 0, 0));
	//ePowerUp->Initialize();
	//ePowerUp->SetPos(Matrix(TRANS, 0.0f, 5.0f, -10.0f));
	bPool = new BulletPool();
	pTank->setBPool(bPool);
	pSkull->setBPool(bPool);
	pSkull2->setBPool(bPool);
	pSkull3->setBPool(bPool);
	pSkull4->setBPool(bPool);
	myHUD = new HUD();
	pTank->SetHUD(myHUD);
	bPool->setHUDPtr(myHUD);
	backgroundMusic = AudioManager::GetMusic("BackgroundMusic");
	backgroundMusic->ChangeVolume(0.1f);
	backgroundMusic->Play();
}

void Level2::SceneEnd()
{
	delete pTank;
	delete nTerrain;
	delete lTerrain;
	//delete ePowerUp;
	delete bPool;
	delete myHUD;
	delete pSkull;
	delete pSkull2;
	delete pSkull3;
	delete pSkull4;
	delete pDog;
	delete pDog2;
	delete pEnemyManager;
	//backgroundMusic->Stop();
}