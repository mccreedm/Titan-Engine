//Cube
//MM 2026

#ifndef _Cube
#define _Cube

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class Tank;
class Bullet;
class GraphicsObject_TextureFlat;

class Cube : public GameObject
{
public:
	Cube();
	Cube(const Cube&) = delete; //none for now
	Cube& operator=(const Cube&) = delete;
	~Cube();

	//no update needed for this one, it doesn't change
	virtual void Draw();

	virtual void Alarm0();
	//virtual void Alarm1();
	virtual void Alarm2();
	virtual void SceneEntry();
	virtual void SceneExit();

	void setScale(float _xFactor, float _yFactor, float _zFactor);
	void setPos(float _xFactor, float _yFactor, float _zFactor);
	void setRotY(float rotFactor);

	void Collision(Tank*) { DebugMsg::out("COLLISION: Cube Collision With Tank\n"); }
	void Collision(Cube*) { DebugMsg::out("SELF: Cube Collision With Cube\n"); }

private:
	GraphicsObject_TextureFlat* pGObj_Cube;
	Matrix CubeScale;
	Matrix CubeRotTrans;
};
#endif _Cube