// LoadAllTextures.cpp
// MM 2026

#include "../Titan.h"
#include "../Asset Managers/Textures/TextureManager.h"

void Titan::LoadAllTextures()
{
	TextureManager::loadTexture("pSpaceFrigateTex", "space_frigate.tga");
	TextureManager::loadTexture("pTextPlane", "grid.tga");

	TextureManager::loadTexture("pHouseText", "Duckweed.tga");
	TextureManager::loadTexture("pEnemyText", "Rocks.tga");

	TextureManager::loadTexture("pTankText", "meshytank.tga");
	TextureManager::loadTexture("pBattleFloorText", "Rocks.tga");
	TextureManager::loadTextureColor("pCubeText", 0, 0, 255, 255);
	TextureManager::loadTexture("pSkullText", "brick-wall.tga");
	TextureManager::loadTexture("pUFOText", "HotPink.tga");
	TextureManager::loadTexture("pBulletText", "sphere.tga");
	TextureManager::loadTexture("pLifeBeaconText", "Stone.tga");
	TextureManager::loadTextureColor("pBasePowerUpText", 1, 0, 0, 1);
	TextureManager::loadTexture("pFirePowerUpText", "fire.tga");
	TextureManager::loadTexture("pElectricPowerUpText", "lightning.tga");
	TextureManager::loadTexture("pGrassText", "Duckweed.tga");
	TextureManager::loadTexture("pIceText", "ice.tga");
	TextureManager::loadTexture("pTerrainText", "sandgrass.tga");
	TextureManager::loadTexture("pTest", "sandgrass.tga");
	TextureManager::loadTexture("pTest2", "HMTest16.tga");
}