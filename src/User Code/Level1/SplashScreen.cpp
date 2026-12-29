//SplashScreen
//MM 2026

#include "SplashScreen.h"
#include "../../TitanEngine Files/Sprites/SpriteFont/SpriteFontManager.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"
#include "./SplashHud.h"

void SplashScreen::Initialize()
{
	myHUD = new SplashHUD();
}

SplashScreen::~SplashScreen()
{
	delete myHUD;
}

void SplashScreen::SceneEnd()
{

}
