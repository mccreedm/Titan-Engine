//SplashHUD.cpp
//MM 2026

#include "SplashHud.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"
#include "../../TitanEngine Files/Sprites/SpriteFont/SpriteFontManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/DebugTools/ScreenLog.h"

//scene switch
#include "../Level1/Level1.h"

SplashHUD::SplashHUD()
{
	Camera* pCamTmp = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_2D);
	cWidth = (float)pCamTmp->getScreenWidth();
	cHeight = (float)pCamTmp->getScreenHeight();

	tankScreen = new TitanSprite("tankSplashScreen");
	tankScreen->setCenter(0, 0);
	gameFont = SpriteFontManager::getDefaultSpriteFont();
	titleString = new SpriteString(gameFont, "Tank Game", (int)-cWidth / 2 + 400, (int)cHeight / 2 - 50);
	controlString = new SpriteString(gameFont, "Press Enter / Space to Play", (int)-cWidth / 2 + 75, (int)-cHeight / 2 + 50);

	SubmitEntry();
}

SplashHUD::~SplashHUD()
{
	SubmitExit();
	delete tankScreen;
	delete titleString;
	delete controlString;
}

void SplashHUD::SceneEntry()
{
	SubmitDrawRegistration();
	SubmitUpdateRegistration();
	SubmitKeyRegistration(AZUL_KEY::KEY_SPACE, KeyEvents::KEY_PRESS);
	SubmitKeyRegistration(AZUL_KEY::KEY_ENTER, KeyEvents::KEY_PRESS);
}

void SplashHUD::SceneExit()
{
	SubmitDrawDeregistration();
	SubmitUpdateDeregistration();
	SubmitKeyDeregistration(AZUL_KEY::KEY_SPACE, KeyEvents::KEY_PRESS);
	SubmitKeyDeregistration(AZUL_KEY::KEY_ENTER, KeyEvents::KEY_PRESS);
}

void SplashHUD::Draw2D()
{
	Camera* pCam2D = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_2D);
	tankScreen->Render(pCam2D);
	titleString->Render();
	controlString->Render();
}

void SplashHUD::KeyPressed(AZUL_KEY k)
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
