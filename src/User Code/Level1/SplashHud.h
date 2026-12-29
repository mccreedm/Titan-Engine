//SplashHUD
//MM 2026

#ifndef _SplashHUD
#define _SplashHUD

//includes
#include "../../TitanEngine Files/Sprites/TitanSprite.h"
#include "../../TitanEngine Files/Sprites/SpriteString/SpriteString.h"
#include "../../TitanEngine Files/Sprites/SpriteFont/SpriteFont.h"
#include "../../TitanEngine Files/Titan.h"
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include <list>

class SplashHUD : public GameObject
{
public:
	SplashHUD();
	SplashHUD(const SplashHUD&) = delete; //none for now
	SplashHUD& operator=(const SplashHUD&) = delete;
	~SplashHUD();

	void SceneEntry();
	void SceneExit();
	virtual void Draw2D() override;
	virtual void KeyPressed(AZUL_KEY _k);

private:
	TitanSprite* tankScreen = nullptr;
	SpriteFont* gameFont;
	SpriteString* titleString;
	SpriteString* controlString;

	//for positioning
	float cWidth;
	float cHeight;
};
#endif _Frigate