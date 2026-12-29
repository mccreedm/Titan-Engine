//Diamond
//MM 2026

#ifndef _Diamond
#define _Diamond

//includes
#include "../../../TitanEngine Files/GameObject/GameObject.h"
#include "../../../TitanEngine Files/Titan.h"

class Tank;
class GraphicsObject_TextureFlat;

class Diamond : public GameObject
{
public:
	Diamond();
	Diamond(const Diamond&) = delete; //none for now
	Diamond& operator=(const Diamond&) = delete;
	~Diamond();

	virtual void Draw();
	void Appear();

	virtual void SceneEntry();
	virtual void SceneExit();

	void setScale(float _xFactor, float _yFactor, float _zFactor);
	void setPos(float _xFactor, float _yFactor, float _zFactor);

	void Collision(Tank*);

private:
	GraphicsObject_TextureFlat* pGObj_Diamond;
	Matrix DiamondScale;
	Matrix DiamondRotTrans;
};
#endif _Diamond