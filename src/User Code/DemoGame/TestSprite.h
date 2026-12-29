//TestSprite
//MM 2026

#ifndef _TestSprite
#define _TestSprite

//includes
#include "../../TitanEngine Files/Sprites/TitanSprite.h"
#include "../../TitanEngine Files/Titan.h"
#include "../../TitanEngine Files/GameObject/Drawable/Drawable.h"

class TestSprite : public Drawable
{
public:
	TestSprite();
	TestSprite(const TestSprite&) = delete; //none for now
	TestSprite& operator=(const TestSprite&) = delete;
	~TestSprite();

	virtual void Draw2D() override;

private:
	TitanSprite* testSprite;
};
#endif _Frigate