//WinScreen.h
//MM 2026

#ifndef _WinScreen
#define _WinScreen

#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Sprites/TitanSprite.h"
#include "../../TitanEngine Files/Sprites/SpriteString/SpriteString.h"
#include "../../TitanEngine Files/Sprites/SpriteFont/SpriteFont.h"
#include "./EndHUD.h"

class WinScreen : public Scene
{
public:
	WinScreen() = default;
	WinScreen(const WinScreen&) = delete; //none for now
	WinScreen& operator=(const WinScreen&) = delete;
	~WinScreen();

	//virtual void Update() override;

private:
	EndHUD* myHUD = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _WinScreen