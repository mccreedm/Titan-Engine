//Week3DemoScene.cpp
//MM 2026

#include "Week3DemoScene.h"

//inanimate
#include "Terrain/GrassTerrain.h"
#include "Terrain/NormalTerrain.h"
#include "Terrain/IceTerrain.h"
#include "Terrain/LavaTerrain.h"
#include "PowerUp/FirePowerUp.h"
#include "PowerUp/ElectricPowerUp.h"
#include "Bullet/BulletPool.h"
#include "Bullet/Bullet.h"
#include "IceBlock.h"
#include "HUD/HUD.h"
#include "../../TitanEngine Files/TerrainClass/TerrainClass.h"
#include "../../TitanEngine Files/TerrainClass/TerrainObjectManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"

//animate
#include "Tank.h"
#include "UFO.h"

#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Titan.h"

void Week3DemoScene::Initialize()
{
	pTank = new Tank();

	//gTerrain = new GrassTerrain();
	//nTerrain = new NormalTerrain();
	//iTerrain = new IceTerrain();
	//lTerrain = new LavaTerrain();
	//pTerrain = new TerrainClass("HMtest.tga", 256, 20, -10, "pTest", 1, 1);
	//pTerrain = new TerrainClass("HMtest.tga", 50, 20, 0, "pTest", 1, 1);
	pTerrain = TerrainObjectManager::getTerrainObj("defaultTerrain");


	pTank->setTerrain(pTerrain);

	pFirePowerUp = new FirePowerUp();
	pElectricPowerUp = new ElectricPowerUp();
	myIceBlock = new IceBlock();

	SetCollisionPair<Tank, FirePowerUp>();
	SetCollisionPair<Tank, ElectricPowerUp>();
	SetCollisionPair<Tank, GrassTerrain>();
	SetCollisionPair<Tank, NormalTerrain>();
	SetCollisionPair<Tank, IceTerrain>();
	SetCollisionPair<Tank, LavaTerrain>();
	SetCollisionPair<IceBlock, Bullet>();
	SetCollisionPair<IceBlock, Tank>();
	SetCollisionTerrain<Tank>(pTerrain);

	//gTerrain->Initialize();
	//nTerrain->Initialize();
	//nTerrain->SetPos(Matrix(TRANS, 250, 0, 0));
	//iTerrain->Initialize();
	//iTerrain->SetPos(Matrix(TRANS, -250, 0, 0));
	//lTerrain->Initialize();
	//lTerrain->SetPos(Matrix(TRANS, 0, 0, -250));
	pFirePowerUp->Initialize();
	pElectricPowerUp->Initialize();
	bPool = new BulletPool();
	pTank->setBPool(bPool);
	myHUD = new HUD();
	pTank->SetHUD(myHUD);
	bPool->setHUDPtr(myHUD);
	pTerrain->CreateTerrain();

}

void Week3DemoScene::SceneEnd()
{
	delete pTank;
	//delete gTerrain;
	//delete nTerrain;
	//delete iTerrain;
	//delete lTerrain;
	delete pFirePowerUp;
	delete pElectricPowerUp;
	delete bPool;
	delete myHUD;
	delete myIceBlock;
}