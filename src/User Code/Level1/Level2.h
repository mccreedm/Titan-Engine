//Level2.h
//MM 2026

#ifndef _Level2
#define _Level2

#include "../../TitanEngine Files/Scene/Scene.h"

//inanimate
class ElectricPowerUp;
class NormalTerrain;
class LavaTerrain;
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

class Level2 : public Scene
{
public:
	Level2() = default;
	Level2(const Level2&) = delete; //none for now
	Level2& operator=(const Level2&) = delete;
	~Level2() = default;

private:
	Tank* pTank = nullptr;
	ElectricPowerUp* ePowerUp = nullptr;
	NormalTerrain* nTerrain = nullptr;
	LavaTerrain* lTerrain = nullptr;
	BulletPool* bPool = nullptr;
	HUD* myHUD = nullptr;
	Music* backgroundMusic = nullptr;
	SkullEnemy* pSkull = nullptr;
	SkullEnemy* pSkull2 = nullptr;
	SkullEnemy* pSkull3 = nullptr;
	SkullEnemy* pSkull4 = nullptr;
	DogEnemy* pDog = nullptr;
	DogEnemy* pDog2 = nullptr;
	EnemyManager* pEnemyManager = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _Level2