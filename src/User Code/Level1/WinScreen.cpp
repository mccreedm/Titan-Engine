//WinScreen
//MM 2026

#include "WinScreen.h"
#include "../../TitanEngine Files/Sprites/SpriteFont/SpriteFontManager.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"
#include "./SplashHud.h"

void WinScreen::Initialize()
{
	myHUD = new EndHUD(true);
}

WinScreen::~WinScreen()
{
	delete myHUD;
}

void WinScreen::SceneEnd()
{

}
