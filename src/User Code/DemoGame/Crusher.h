//Crusher
//MM 2026

#ifndef _Crusher
#define _Crusher

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class Tank;
class Bullet;
class GraphicsObject_TextureFlat;

class Crusher : public GameObject
{
public:
	Crusher();
	Crusher(const Crusher&) = delete; //none for now
	Crusher& operator=(const Crusher&) = delete;
	~Crusher();

	void SceneEntry();
	void SceneExit();

	virtual void Draw();
	virtual void Update();

	void setScale(float _xFactor, float _yFactor, float _zFactor);
	void setPos(float _xFactor, float _yFactor, float _zFactor);

	void Collision(Tank*);
	void Collision(Bullet*);

private:
	GraphicsObject_TextureFlat* pGObj_Crusher;
	Matrix CrusherScale;
	Matrix CrusherRotTrans;
	float yLoc = 10.0f;
	float xLoc = 0.0f;
	float zLoc = 140.0f;
	float yMove = 0.5f;
	int health = 3;
};
#endif _Crusher