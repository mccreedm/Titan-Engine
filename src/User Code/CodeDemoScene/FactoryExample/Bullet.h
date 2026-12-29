// Bullet
// Andre Berthiaume, Aug 2012

#ifndef _Bullet
#define _Bullet

#include "../../TitanEngine Files/GameObject/GameObject.h"

//Forward declarations
class GameObject;
class BulletFactory;

class GraphicsObject_TextureFlat; //this is what the plane is so let's forward dec it
class GraphicsObject_ColorNoTexture;  //this is what the axis is so let's forward dec it

class Bullet : public GameObject
{
public:
	Bullet();
	//Bullet() = delete;
	Bullet(const Bullet&) = delete;
	Bullet& operator=(const Bullet&) = delete;
	~Bullet() = default;

	virtual void Update();
	virtual void Draw();
	virtual void Destroy();
	//virtual void Alarm0();
	void Initialize();

private:
	GraphicsObject_TextureLight* pGObj_Bullet;

	Vect LightColor = Vect(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos = Vect(1.0f, 1.0f, 1.0f, 1.0f);
	Vect Blue = Vect(0.0f, 0.0f, 1.0f, 1.0f);

	Matrix ShipScale;
	Matrix ShipRotTrans;
	const float ShipTransSpeed = 1;
	const float ShipRotAng = .05f;
	bool BsphereToggle = false;
};

#endif _Bullet