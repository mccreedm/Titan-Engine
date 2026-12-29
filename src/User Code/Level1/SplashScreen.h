//SplashScreen.h
//MM 2026

#ifndef _SplashScreen
#define _SplashScreen

#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Sprites/TitanSprite.h"
#include "../../TitanEngine Files/Sprites/SpriteString/SpriteString.h"
#include "../../TitanEngine Files/Sprites/SpriteFont/SpriteFont.h"
#include "./SplashHud.h"

class SplashScreen : public Scene
{
public:
	SplashScreen() = default;
	SplashScreen(const SplashScreen&) = delete; //none for now
	SplashScreen& operator=(const SplashScreen&) = delete;
	~SplashScreen();

	//virtual void Update() override;

private:
	SplashHUD* myHUD = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _SplashScreen