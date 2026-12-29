//LifeBeacon
//MM 2026

#ifndef _LifeBeacon
#define _LifeBeacon

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class Tank;
class UFO;
class Diamond;
class GraphicsObject_TextureFlat;

class LifeBeacon : public GameObject
{
public:
	LifeBeacon();
	LifeBeacon(const LifeBeacon&) = delete; //none for now
	LifeBeacon& operator=(const LifeBeacon&) = delete;
	~LifeBeacon();

	//no update needed for this one, it doesn't change
	virtual void Draw();

	virtual void SceneEntry();
	virtual void SceneExit();

	void setScale(float _xFactor, float _yFactor, float _zFactor);
	void setPos(float _xFactor, float _yFactor, float _zFactor);

	void Collision(Tank*);
	void setUFO(UFO* _ufo) { pUFO = _ufo; }
	void setDiamond(Diamond* _d) { pDiamond = _d; }

private:
	GraphicsObject_TextureFlat* pGObj_LifeBeacon;
	Matrix LifeBeaconScale;
	Matrix LifeBeaconRotTrans;
	UFO* pUFO;
	Diamond* pDiamond;
};
#endif _LifeBeacon