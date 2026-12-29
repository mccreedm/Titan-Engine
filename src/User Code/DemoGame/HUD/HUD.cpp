//HUD.cpp
//MM 2026

#include "HUD.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"
#include "../../../TitanEngine Files/Sprites/SpriteFont/SpriteFontManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"
#include "../../../TitanEngine Files/DebugTools/ScreenLog.h"

HUD::HUD()
{
	Camera* pCamTmp = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_2D);
	cWidth = (float)pCamTmp->getScreenWidth();
	cHeight = (float)pCamTmp->getScreenHeight();

	heartSprite1 = new TitanSprite("heartSprite");
	heartSprite1->setScaleFactor(0.3f, 0.3f);
	heartSprite1->setCenter(cWidth/2 - 50, cHeight/2 - 50);
	heartSprites.push_back(heartSprite1);

	heartSprite2 = new TitanSprite("heartSprite");
	heartSprite2->setScaleFactor(0.3f, 0.3f);
	heartSprite2->setCenter(cWidth/2 - 125, cHeight/2 - 50);
	heartSprites.push_back(heartSprite2);

	heartSprite3 = new TitanSprite("heartSprite");
	heartSprite3->setScaleFactor(0.3f, 0.3f);
	heartSprite3->setCenter(cWidth/2 - 200, cHeight/2 - 50);
	heartSprites.push_back(heartSprite3);

	gameOverSprite = new TitanSprite("gameOverSprite");
	gameOverSprite->setScaleFactor(1.0f, 1.0f);
	gameOverSprite->setCenter(0, 0);

	gameFont = SpriteFontManager::getDefaultSpriteFont();

	livesString = new SpriteString(gameFont, "Lives: ", (int)cWidth / 2 - 475, (int)cHeight / 2 - 50);
	scoreString = new SpriteString(gameFont, "Score: " + std::to_string(score), (int)-cWidth/2 + 25, (int)cHeight / 2 - 50);
	controlString = new SpriteString(gameFont, "Controls: WASD to Move, F to Shoot", (int)-cWidth / 2 + 500, (int)-cHeight / 2 + 50);
	controlString->changeTextScale(1.f, 1.f);
	controlString->changeSpacing(20);

	SubmitEntry();
}

void HUD::SceneEntry()
{
	SubmitDrawRegistration();
	SubmitUpdateRegistration();
}

void HUD::SceneExit()
{
	SubmitDrawDeregistration();
	SubmitUpdateDeregistration();
}

HUD::~HUD()
{
	SubmitExit();
	delete gameOverSprite;
	for (auto h : heartSprites)
	{
		delete h;
	}
	heartSprites.clear();
	delete livesString;
	delete scoreString;
	delete controlString;
	//delete gameFont;
}

void HUD::Draw2D()
{
	Camera* pCam2D = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_2D);	
	for (auto h : heartSprites)
	{
		h->Render(pCam2D);
	}
	if (gameOver == true)
	{
		gameOverSprite->Render(pCam2D);
	}
	livesString->Render();
	scoreString->Render();
	controlString->Render();
}

void HUD::Update()
{
}

void HUD::updateScore(int points)
{
	score += points;
	scoreString->changeTextScale(3.0f, 3.0f);
	scoreString->changeSpacing(35);
	scoreString->Set(gameFont, "Score: " + std::to_string(score), (int)-cWidth / 2 + 25, (int)cHeight / 2 - 50);
	scoreString->Render();
	ScreenLog::Add("Added points to score.");
}

void HUD::subtractHealth()
{
	if (heartSprites.empty()) return;
	delete heartSprites.back();
	heartSprites.pop_back();
}

void HUD::gameOverScreen()
{
	gameOver = true;
}
