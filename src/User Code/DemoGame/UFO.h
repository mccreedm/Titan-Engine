//UFO
//MM 2026

#ifndef _UFO
#define _UFO

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class Cube;

class GraphicsObject_TextureFlat;
class GraphicsObject_ColorNoTexture;

class UFO : public GameObject
{
public:
	UFO();
	UFO(const UFO&) = delete; //none for now
	UFO& operator=(const UFO&) = delete;
	~UFO();

	virtual void Draw();
	virtual void Update();

	virtual void SceneEntry();
	virtual void SceneExit();

	void setScale(float _xFactor, float _yFactor, float _zFactor);
	void setPos(float _xFactor, float _yFactor, float _zFactor);
	void setRotRadius(float newR) { rotRadius = newR; }
	void setRotSpeed(float newInc) { inc = newInc; }

private:
	GraphicsObject_TextureLight* pGObj_UFO;

	Vect LightColor = Vect(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos = Vect(1.0f, 1.0f, 1.0f, 1.0f);
	Vect Blue = Vect(0.0f, 0.0f, 1.0f, 1.0f);

	Matrix UFOScale;
	Matrix UFORotTrans;
	const float ShipTransSpeed = 1;
	const float ShipRotAng = .05f;
	float rotTmp = 0.0f;
	float inc = 0.02f;
	float rotRadius = 30.0f;
};
#endif _Frigate