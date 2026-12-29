// LoadAllResources.cpp
// MM 2026 based on AB 2012

#include "../Titan.h"
//#include "../Asset Managers/Shaders/ShaderManager.h"
//#include "../Asset Managers/Textures/TextureManager.h"
#include "../TerrainClass/TerrainObjectManager.h"
//#include "../Asset Managers/Images/ImageManager.h"
#include "../Asset Managers/Model/ModelManager.h"
#include "../Audio Library/AudioManager.h"
#include "../Scene/SceneManager.h"
#include "../Sprites/SpriteFont/SpriteFontManager.h"
#include "../../User Code/CodeDemoScene/SceneDemo.h"
#include "../../User Code/DemoGame/DemoGame.h"
#include "../../User Code/DemoGame/AudioDemoScene.h"
#include "../../User Code/DemoGame/Week3DemoScene.h"
#include "../../User Code/Level1/Level1.h"
#include "../../User Code/Level1/SplashScreen.h"

//formatted like the one from centipede

void Titan::LoadAllResources()
{
	LoadAllShaders();
	LoadAllTextures();
	LoadAllModels();
	LoadAllSprites();

	TerrainObjectManager::loadTerrain("defaultTerrain", "HMtest.tga", 256, 20, -10, "pTest", 1, 1);

	//ShaderManager::loadShaders("pShaderObject_texture", "textureFlatRender");
	//ShaderManager::loadShaders("pShaderObject_textureLight", "textureLightRender");
	//ShaderManager::loadShaders("pShaderObject_constantColor", "colorConstantRender");
	//ShaderManager::loadShaders("pShaderObject_colorNoTexture", "colorNoTextureRender");

	//TextureManager::loadTexture("pSpaceFrigateTex", "space_frigate.tga");
	//TextureManager::loadTexture("pTextPlane", "grid.tga");

	//ModelManager::loadModel("pModelAxis", "Axis.azul");
	//ModelManager::loadModel("pModelSpaceFrigate", "space_frigate.azul");
	//ModelManager::loadModel("pModelPlane", 400, 2, 2);
	//ModelManager::loadModel("pModelSphere", Model::PreMadeModels::UnitSphere);

	//for scene demos

	//TextureManager::loadTexture("pHouseText", "Duckweed.tga");
	//TextureManager::loadTexture("pEnemyText", "Rocks.tga");

	//ModelManager::loadModel("pHouseTmp", "Cottage.azul");
	//ModelManager::loadModel("pEnemyTmp", "pyramid.azul");
	//SceneManager::SetStartScene(new SceneDemo());

	//TerrainObjectManager::loadTerrain("defaultTerrain", "HMtest.tga", 256, 20, -10, "pTest", 1, 1);

	//for my game

	//TextureManager::loadTexture("pTankText", "meshytank.tga");
	//TextureManager::loadTexture("pBattleFloorText", "Rocks.tga");
	//TextureManager::loadTextureColor("pCubeText", 0, 0, 255, 255);
	//TextureManager::loadTexture("pSkullText", "brick-wall.tga");
	//TextureManager::loadTexture("pUFOText", "HotPink.tga");
	//TextureManager::loadTexture("pBulletText", "sphere.tga");
	//TextureManager::loadTexture("pLifeBeaconText", "Stone.tga");
	//TextureManager::loadTextureColor("pBasePowerUpText", 1, 0, 0, 1);
	//TextureManager::loadTexture("pFirePowerUpText", "fire.tga");
	//TextureManager::loadTexture("pElectricPowerUpText", "lightning.tga");
	//TextureManager::loadTexture("pGrassText", "Duckweed.tga");
	//TextureManager::loadTexture("pIceText", "ice.tga");
	//TextureManager::loadTexture("pTerrainText", "sandgrass.tga");
	//TextureManager::loadTexture("pTest", "sandgrass.tga");
	//TextureManager::loadTexture("pTest2", "HMTest16.tga");

	//LoadAllTextures();


	//ModelManager::loadModel("pTankTmp", "meshytank.azul");
	//ModelManager::loadModel("pBattleFloorTmp", 200, 2, 2);
	//ModelManager::loadModel("pCubeTmp", Model::PreMadeModels::UnitBox_WF);
	//ModelManager::loadModel("pUFOTmp", "ufo.azul");
	//ModelManager::loadModel("pBulletTmp", Model::PreMadeModels::UnitSphere);
	//ModelManager::loadModel("pDiamondTmp", Model::PreMadeModels::UnitEgg);
	//ModelManager::loadModel("pSkullTmp", "CraneoFBX.azul");
	//ModelManager::loadModel("pDogTmp", "uploads_files_5388322_corgi_HP.azul");

	//sprites
	//TextureManager::loadTexture("pHeartText", "heart.tga");
	//ImageManager::loadImage("heartSprite", TextureManager::getTexture("pHeartText"));
	//TextureManager::loadTexture("pGameOverText", "gameover.tga");
	//ImageManager::loadImage("gameOverSprite", TextureManager::getTexture("pGameOverText"));
	//TextureManager::loadTexture("pTankBackgroundText", "tankgame.tga");
	//ImageManager::loadImage("tankSplashScreen", TextureManager::getTexture("pTankBackgroundText"));
	//TextureManager::loadTexture("pGameWinBackground", "tank2.tga");
	//ImageManager::loadImage("tankGameWin", TextureManager::getTexture("pGameWinBackground"));
	//TextureManager::loadTexture("pGameOverBackground", "tank3.tga");
	//ImageManager::loadImage("tankGameOver", TextureManager::getTexture("pGameOverBackground"));

	//sfs
	//SpriteFontManager::loadSpriteFont("GameFont", "GameFont");

	//bsphere
	//ModelManager::loadModel("pBSphereTmp", Model::PreMadeModels::UnitSphere);

	//audio
	AudioManager::LoadSFX("SkeletonMusic", "spookywind.wav");
	//AudioManager::LoadSFX("barkSound", "dognoise.wav");
	AudioManager::LoadSFX("BulletSound", "bullet.wav");
	AudioManager::LoadMusic("BackgroundMusic", "backgroundmusic.wav");

	//SceneManager::SetStartScene(new AudioDemoScene());
	//SceneManager::SetStartScene(new Week3DemoScene());
	SceneManager::SetStartScene(new SplashScreen());

}

