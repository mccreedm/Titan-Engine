//AudioDemoScene.h
//MM 2026

#ifndef _AudioDemoScene
#define _AudioDemoScene

#include "../../TitanEngine Files/Scene/Scene.h"

//inanimate
class FirePowerUp;
class NormalTerrain;
class BulletPool;
class HUD;
class Music;
class EnemyManager;

//animate
class Tank;
class SkullEnemy;
class DogEnemy;

class AudioDemoScene : public Scene
{
public:
	AudioDemoScene() = default;
	AudioDemoScene(const AudioDemoScene&) = delete; //none for now
	AudioDemoScene& operator=(const AudioDemoScene&) = delete;
	~AudioDemoScene() = default;

private:
	Tank* pTank = nullptr;
	NormalTerrain* nTerrain = nullptr;
	BulletPool* bPool = nullptr;
	HUD* myHUD = nullptr;
	Music* backgroundMusic = nullptr;
	SkullEnemy* pSkull = nullptr;
	SkullEnemy* pSkull2 = nullptr;
	DogEnemy* pDog = nullptr;
	EnemyManager* pEnemyManager = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _AudioDemoScene