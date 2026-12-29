//HUD
//MM 2026

#ifndef _HUD
#define _HUD

//includes
#include "../../../TitanEngine Files/Sprites/TitanSprite.h"
#include "../../../TitanEngine Files/Sprites/SpriteString/SpriteString.h"
#include "../../../TitanEngine Files/Sprites/SpriteFont/SpriteFont.h"
#include "../../../TitanEngine Files/Titan.h"
#include "../../../TitanEngine Files/GameObject/GameObject.h"
#include <list>

class HUD : public GameObject
{
public:
	HUD();
	HUD(const HUD&) = delete; //none for now
	HUD& operator=(const HUD&) = delete;
	~HUD();

	void SceneEntry();
	void SceneExit();
	virtual void Draw2D() override;
	virtual void Update() override;

	void subtractHealth();
	void gameOverScreen();
	bool isHealthZero() { return heartSprites.empty(); }
	void updateScore(int points);

private:
	std::list<TitanSprite*> heartSprites;
	TitanSprite* heartSprite1;
	TitanSprite* heartSprite2;
	TitanSprite* heartSprite3;

	TitanSprite* gameOverSprite;

	SpriteFont* gameFont;
	SpriteString* livesString;
	SpriteString* scoreString;
	SpriteString* controlString;
	bool gameOver = false;
	int score = 0;

	//for positioning
	float cWidth;
	float cHeight;
};
#endif _Frigate