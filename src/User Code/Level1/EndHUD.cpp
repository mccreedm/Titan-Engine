//EndHUD.cpp
//MM 2026

#include "EndHUD.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"
#include "../../TitanEngine Files/Sprites/SpriteFont/SpriteFontManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/DebugTools/ScreenLog.h"

//scene switch
#include "../Level1/Level1.h"

EndHUD::EndHUD(bool win)
{
	Camera* pCamTmp = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_2D);
	cWidth = (float)pCamTmp->getScreenWidth();
	cHeight = (float)pCamTmp->getScreenHeight();
	gameFont = SpriteFontManager::getDefaultSpriteFont();
	if (win)
	{
		tankScreen = new TitanSprite("tankGameWin");
		tankScreen->setCenter(0, 0);
		tankScreen->setScaleFactor(3, 3);
		winLossString = new SpriteString(gameFont, "YOU WIN!!!!", (int)-cWidth / 2 + 400, (int)cHeight / 2 - 50);
		controlString = new SpriteString(gameFont, "Press Enter / Space to Replay", (int)-cWidth / 2 + 55, (int)-cHeight / 2 + 50);
	}
	else
	{
		tankScreen = new TitanSprite("tankGameOver");
		tankScreen->setCenter(0, 0);
		tankScreen->setScaleFactor(3, 3);
		winLossString = new SpriteString(gameFont, "YOU LOSE.", (int)-cWidth / 2 + 400, (int)cHeight / 2 - 50);
		controlString = new SpriteString(gameFont, "Press Enter / Space to Retry", (int)-cWidth / 2 + 75, (int)-cHeight / 2 + 50);
	}
	SubmitEntry();
}

EndHUD::~EndHUD()
{
	SubmitExit();
	delete tankScreen;
	delete winLossString;
	delete controlString;
}

void EndHUD::SceneEntry()
{
	SubmitDrawRegistration();
	SubmitUpdateRegistration();
	SubmitKeyRegistration(AZUL_KEY::KEY_SPACE, KeyEvents::KEY_PRESS);
	SubmitKeyRegistration(AZUL_KEY::KEY_ENTER, KeyEvents::KEY_PRESS);
}

void EndHUD::SceneExit()
{
	SubmitDrawDeregistration();
	SubmitUpdateDeregistration();
	SubmitKeyDeregistration(AZUL_KEY::KEY_SPACE, KeyEvents::KEY_PRESS);
	SubmitKeyDeregistration(AZUL_KEY::KEY_ENTER, KeyEvents::KEY_PRESS);
}

void EndHUD::Draw2D()
{
	Camera* pCam2D = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_2D);
	tankScreen->Render(pCam2D);
	winLossString->Render();
	controlString->Render();
}

void EndHUD::KeyPressed(AZUL_KEY k)
{
	switch (k)
	{
	case AZUL_KEY::KEY_ENTER:
		SceneManager::SetNextScene(new Level1);
		break;
	case AZUL_KEY::KEY_SPACE:
		SceneManager::SetNextScene(new Level1);
		break;
	}
}
