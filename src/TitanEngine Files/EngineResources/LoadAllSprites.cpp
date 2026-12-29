// LoadAllSprites.cpp
// MM 2026

#include "../Titan.h"
#include "../Asset Managers/Textures/TextureManager.h"
#include "../Asset Managers/Images/ImageManager.h"

void Titan::LoadAllSprites()
{
	TextureManager::loadTexture("pHeartText", "heart.tga");
	ImageManager::loadImage("heartSprite", TextureManager::getTexture("pHeartText"));
	TextureManager::loadTexture("pGameOverText", "gameover.tga");
	ImageManager::loadImage("gameOverSprite", TextureManager::getTexture("pGameOverText"));
	TextureManager::loadTexture("pTankBackgroundText", "tankgame.tga");
	ImageManager::loadImage("tankSplashScreen", TextureManager::getTexture("pTankBackgroundText"));
	TextureManager::loadTexture("pGameWinBackground", "tank2.tga");
	ImageManager::loadImage("tankGameWin", TextureManager::getTexture("pGameWinBackground"));
	TextureManager::loadTexture("pGameOverBackground", "tank3.tga");
	ImageManager::loadImage("tankGameOver", TextureManager::getTexture("pGameOverBackground"));
}