//IceBlock
//MM 2026

#ifndef _IceBlock
#define _IceBlock

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class Tank;
class Bullet;
class GraphicsObject_TextureFlat;

class IceBlock : public GameObject
{
public:
	IceBlock();
	IceBlock(const IceBlock&) = delete; //none for now
	IceBlock& operator=(const IceBlock&) = delete;
	~IceBlock();

	virtual void Draw();

	virtual void SceneEntry();
	virtual void SceneExit();

	void setScale(float _xFactor, float _yFactor, float _zFactor);
	void setPos(float _xFactor, float _yFactor, float _zFactor);
	void setRotY(float rotFactor);

	void Collision(Bullet* _b);
	void Collision(Tank*) {};

private:
	GraphicsObject_TextureFlat* pGObj_IceBlock;
	Matrix IceBlockScale;
	Matrix IceBlockRotTrans;
};
#endif _IceBlock