//House
//MM 2026

#ifndef _House
#define _House

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class Enemy;

class GraphicsObject_TextureFlat; //this is what the plane is so let's forward dec it
class GraphicsObject_ColorNoTexture;  //this is what the axis is so let's forward dec it

class House : public GameObject
{
public:
	House();
	House(const House&) = delete; //none for now
	House& operator=(const House&) = delete;
	~House();

	virtual void Draw();
	virtual void Update();
	virtual void KeyPressed(AZUL_KEY _k);
	void UpdateCamera(Camera* pCam3D);

	void Collision(Enemy*) { DebugMsg::out("COLLISION: House Collision With Enemy\n"); }

private:
	GraphicsObject_TextureLight* pGObj_House;
	GraphicsObject_WireframeConstantColor* pGObj_SpaceshipBSphere;

	Vect LightColor = Vect(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos = Vect(1.0f, 1.0f, 1.0f, 1.0f);
	Vect Blue = Vect(0.0f, 0.0f, 1.0f, 1.0f);

	Matrix ShipScale;
	Matrix ShipRotTrans;
	const float ShipTransSpeed = 1;
	const float ShipRotAng = .05f;
	bool BsphereToggle = false;
};
#endif _Frigate