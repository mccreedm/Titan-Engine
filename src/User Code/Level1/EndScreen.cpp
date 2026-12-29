//EndScreen
//MM 2026

#include "EndScreen.h"
#include "../../TitanEngine Files/Sprites/SpriteFont/SpriteFontManager.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"
#include "./SplashHud.h"

void EndScreen::Initialize()
{
	myHUD = new EndHUD(false);
}

EndScreen::~EndScreen()
{
	delete myHUD;
}

void EndScreen::SceneEnd()
{

}
