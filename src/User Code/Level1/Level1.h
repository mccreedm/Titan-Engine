//Level1.h
//MM 2026

#ifndef _Level1
#define _Level1

#include "../../TitanEngine Files/Scene/Scene.h"

//inanimate
class FirePowerUp;
class GrassTerrain;
class IceTerrain;
class BulletPool;
class TerrainClass;
class IceBlock;
class HUD;
class Music;
class EnemyManager;

//animate
class Tank;
class SkullEnemy;
class DogEnemy;

class Level1 : public Scene
{
public:
	Level1() = default;
	Level1(const Level1&) = delete; //none for now
	Level1& operator=(const Level1&) = delete;
	~Level1() = default;

private:
	Tank* pTank = nullptr;
	FirePowerUp* pFirePowerUp = nullptr;
	GrassTerrain* gTerrain = nullptr;
	IceTerrain* iTerrain = nullptr;
	BulletPool* bPool = nullptr;
	HUD* myHUD = nullptr;
	IceBlock* myIceBlock;
	IceBlock* myIceBlock2;
	IceBlock* myIceBlock3;
	IceBlock* myIceBlock4;
	IceBlock* myIceBlock5;
	Music* backgroundMusic = nullptr;
	SkullEnemy* pSkull = nullptr;
	SkullEnemy* pSkull2 = nullptr;
	DogEnemy* pDog = nullptr;
	EnemyManager* pEnemyManager = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _Level1