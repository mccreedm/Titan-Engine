//Level1.cpp
//MM 2026

#include "Level1.h"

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

void Level1::Initialize()
{
	pTank = new Tank();

	gTerrain = new GrassTerrain();
	iTerrain = new IceTerrain();

	pFirePowerUp = new FirePowerUp();
	myIceBlock = new IceBlock();
	myIceBlock->setPos(-50.0f, 5.0f, 50.0f);
	myIceBlock2 = new IceBlock();
	myIceBlock2->setPos(-75.0f, 5.0f, -25.0f);
	myIceBlock3 = new IceBlock();
	myIceBlock3->setPos(-150.0f, 5.0f, 75.0f);
	myIceBlock4 = new IceBlock();
	myIceBlock4->setPos(-50.0f, 5.0f, 30.0f);
	//myIceBlock5 = new IceBlock();
	//myIceBlock5->setPos(-175.0f, 5.0f, -50.0f);

	pEnemyManager = new EnemyManager();

	pSkull = new SkullEnemy();
	pEnemyManager->setSkullCount(2);
	pSkull->setEM(pEnemyManager);
	pSkull->SetTankPtr(pTank);
	pSkull->setPos(-150.0f, 6.0f, 55.0f);

	pSkull2 = new SkullEnemy();
	pSkull2->setEM(pEnemyManager);
	pSkull2->SetTankPtr(pTank);
	pSkull2->setPos(-60.0f, 6.0f, -50.0f);

	pDog = new DogEnemy();
	pEnemyManager->setDogCount(1);
	pDog->setEM(pEnemyManager);
	pDog->SetTankPtr(pTank);
	pDog->setPos(50.0f, 6.0f, 50.0f);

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
	SetCollisionPair<DogEnemy, Tank>();
	SetCollisionPair<DogEnemy, Bullet>();
	SetCollisionPair<Tank, Bullet>();
	SetCollisionTerrain<Tank>(pTerrain);

	gTerrain->Initialize();
	gTerrain->SetPos(Matrix(TRANS, 100, 0, 0));
	iTerrain->Initialize();
	iTerrain->SetPos(Matrix(TRANS, -100, 0, 0));
	pFirePowerUp->Initialize();
	pFirePowerUp->SetPos(Matrix(TRANS, 0.0f, 5.0f, -10.0f));
	bPool = new BulletPool();
	pTank->setBPool(bPool);
	pSkull->setBPool(bPool);
	pSkull2->setBPool(bPool);
	myHUD = new HUD();
	pTank->SetHUD(myHUD);
	bPool->setHUDPtr(myHUD);
	backgroundMusic = AudioManager::GetMusic("BackgroundMusic");
	backgroundMusic->ChangeVolume(0.1f);
	backgroundMusic->Play();
}

void Level1::SceneEnd()
{
	delete pTank;
	delete gTerrain;
	delete iTerrain;
	delete pFirePowerUp;
	delete bPool;
	delete myHUD;
	delete myIceBlock;
	delete myIceBlock2;
	delete myIceBlock3;
	delete myIceBlock4;
	//delete myIceBlock5;
	delete pSkull;
	delete pSkull2;
	delete pEnemyManager;
	delete pDog;
	backgroundMusic->Stop();
}