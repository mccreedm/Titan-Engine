//AudioDemoScene.cpp
//MM 2026

#include "AudioDemoScene.h"

//inanimate
#include "../DemoGame/Terrain/NormalTerrain.h"
#include "../DemoGame/PowerUp/FirePowerUp.h"
#include "../DemoGame/PowerUp/ElectricPowerUp.h"
#include "../DemoGame/Bullet/BulletPool.h"
#include "../DemoGame/Bullet/Bullet.h"
#include "../DemoGame/IceBlock.h"
#include "../DemoGame/HUD/HUD.h"
#include "../DemoGame/SkullEnemy/SkullEnemy.h"
#include "../Level1/EnemyManager.h"
#include "../../TitanEngine Files/Audio Library/AudioManager.h"

//animate
#include "../DemoGame/Tank.h"
#include "../DemoGame/UFO.h"

#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Titan.h"

/// <summary>
/// In this scene, there are two skulls to the left and right of the player. Each plays a noise. Move left and right and you will see the change!<br>
/// There is also background music that has been altered with ChangeVolume and ChangePitch. Please feel free to adjust the values!
/// </summary>
void AudioDemoScene::Initialize()
{
	pTank = new Tank();

	nTerrain = new NormalTerrain();
	pEnemyManager = new EnemyManager();

	pSkull = new SkullEnemy();
	pEnemyManager->setSkullCount(2);
	pSkull->setEM(pEnemyManager);
	pSkull->SetTankPtr(pTank);
	pSkull->setPos(-20.0f, 6.0f, 0.0f);

	pSkull2 = new SkullEnemy();
	pSkull2->setEM(pEnemyManager);
	pSkull2->SetTankPtr(pTank);
	pSkull2->setPos(20.0f, 6.0f, 0.0f);

	SetCollisionPair<Tank, NormalTerrain>();
	SetCollisionPair<IceBlock, Bullet>();
	SetCollisionPair<IceBlock, Tank>();
	SetCollisionPair<SkullEnemy, Tank>();
	SetCollisionPair<SkullEnemy, Bullet>();
	SetCollisionPair<Tank, Bullet>();

	nTerrain->Initialize();
	nTerrain->SetPos(Matrix(TRANS, 0, 0, 0));
	bPool = new BulletPool();
	pTank->setBPool(bPool);
	pSkull->setBPool(bPool);
	pSkull2->setBPool(bPool);
	myHUD = new HUD();
	pTank->SetHUD(myHUD);
	bPool->setHUDPtr(myHUD);

	//Audio Demo
	backgroundMusic = AudioManager::GetMusic("BackgroundMusic");
	backgroundMusic->ChangeVolume(0.1f);
	backgroundMusic->ChangePitch(1.5f);
	backgroundMusic->Play();
}

/// <summary>
/// If you're going straight to another scene, make sure to stop the music!
/// </summary>
void AudioDemoScene::SceneEnd()
{
	delete pTank;
	delete nTerrain;
	delete bPool;
	delete myHUD;
	delete pSkull;
	delete pSkull2;
	delete pEnemyManager;
	backgroundMusic->Stop();
}