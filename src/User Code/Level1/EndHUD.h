//EndHUD
//MM 2026

#ifndef _EndHUD
#define _EndHUD

//includes
#include "../../TitanEngine Files/Sprites/TitanSprite.h"
#include "../../TitanEngine Files/Sprites/SpriteString/SpriteString.h"
#include "../../TitanEngine Files/Sprites/SpriteFont/SpriteFont.h"
#include "../../TitanEngine Files/Titan.h"
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include <list>

class EndHUD : public GameObject
{
public:
	EndHUD(bool win);
	EndHUD(const EndHUD&) = delete; //none for now
	EndHUD& operator=(const EndHUD&) = delete;
	~EndHUD();

	void SceneEntry();
	void SceneExit();
	virtual void Draw2D() override;
	virtual void KeyPressed(AZUL_KEY _k);

private:
	TitanSprite* tankScreen = nullptr;
	SpriteFont* gameFont;
	SpriteString* winLossString;
	SpriteString* controlString;

	//for positioning
	float cWidth;
	float cHeight;
};
#endif _Frigate