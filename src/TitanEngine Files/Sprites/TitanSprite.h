//TitanSprite.h
//MM 2026

#ifndef _TitanSprite
#define _TitanSprite

#include "Camera.h"
#include "Rect.h"

class GraphicsObject_Sprite;

class TitanSprite
{
public:
	TitanSprite() = delete; //don't need a default cons here
	
	TitanSprite(std::string imgKey);
	TitanSprite(const TitanSprite&) = delete; //none for now
	TitanSprite& operator=(const TitanSprite&) = delete;
	virtual ~TitanSprite();

	int getWidth() { return (int)scaleX; }
	int getHeight() { return (int)scaleY; }

	float getAngle() { return angle; }
	void setAngle(float _a) { angle = _a; }

	void setCenter(float offsetX, float offsetY);
	void setPos(float x, float y);
	void setScaleFactor(float _scaleX, float _scaleY);
	void setScalePixel(float width, float height);

	void Render(Camera* pCam2D);

private:
	float angle = 0.0f;
	float centerX = 0.0f;
	float centerY = 0.0f;
	float scaleX = 1.0f;
	float scaleY = 1.0f;

	GraphicsObject_Sprite* pGOSprite;
	Rect* nRect;
};
#endif _TitanSprite