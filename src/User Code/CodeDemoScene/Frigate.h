//Frigate
//MM 2026

#ifndef _Frigate
#define _Frigate

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class GraphicsObject_TextureFlat; //this is what the plane is so let's forward dec it
class GraphicsObject_ColorNoTexture;  //this is what the axis is so let's forward dec it

class Frigate : public GameObject
{
public:
	Frigate();
	Frigate(const Frigate&) = delete; //none for now
	Frigate& operator=(const Frigate&) = delete;
	~Frigate();

	virtual void Draw();
	virtual void Update();

private:
	GraphicsObject_TextureLight* pGObj_SpaceFrigateLight;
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