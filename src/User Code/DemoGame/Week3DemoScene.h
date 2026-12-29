//Week3DemoScene.h
//MM 2026

#ifndef _Week3DemoScene
#define _Week3DemoScene

#include "../../TitanEngine Files/Scene/Scene.h"

//inanimate
class FirePowerUp;
class ElectricPowerUp;
class GrassTerrain;
class NormalTerrain;
class IceTerrain;
class LavaTerrain;
class BulletPool;
class TerrainClass;
class IceBlock;
class HUD;

//animate
class Tank;

class Week3DemoScene : public Scene
{
public:
	Week3DemoScene() = default;
	Week3DemoScene(const Week3DemoScene&) = delete; //none for now
	Week3DemoScene& operator=(const Week3DemoScene&) = delete;
	~Week3DemoScene() = default;

private:
	Tank* pTank = nullptr;
	FirePowerUp* pFirePowerUp = nullptr;
	ElectricPowerUp* pElectricPowerUp = nullptr;
	GrassTerrain* gTerrain = nullptr;
	NormalTerrain* nTerrain = nullptr;
	IceTerrain* iTerrain = nullptr;
	LavaTerrain* lTerrain = nullptr;
	BulletPool* bPool = nullptr;
	HUD* myHUD = nullptr;
	IceBlock* myIceBlock;
	//TerrainClass* pTerrain = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _Week3DemoScene