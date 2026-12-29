//EndScreen.h
//MM 2026

#ifndef _EndScreen
#define _EndScreen

#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Sprites/TitanSprite.h"
#include "../../TitanEngine Files/Sprites/SpriteString/SpriteString.h"
#include "../../TitanEngine Files/Sprites/SpriteFont/SpriteFont.h"
#include "./EndHUD.h"

class EndScreen : public Scene
{
public:
	EndScreen() = default;
	EndScreen(const EndScreen&) = delete; //none for now
	EndScreen& operator=(const EndScreen&) = delete;
	~EndScreen();

	//virtual void Update() override;

private:
	EndHUD* myHUD = nullptr;
	virtual void Initialize();
	virtual void SceneEnd();
};


#endif _EndScreen