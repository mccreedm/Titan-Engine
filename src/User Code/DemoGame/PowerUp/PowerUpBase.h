//PowerUpBase
//MM 2026

#ifndef _PowerUpBase
#define _PowerUpBase

#include "../../../TitanEngine Files/GameObject/GameObject.h"
class GraphicsObject_TextureFlat;

class PowerUpBase : public GameObject
{
public:
	PowerUpBase();
	PowerUpBase(const PowerUpBase&) = delete; //none for now
	PowerUpBase& operator=(const PowerUpBase&) = delete;
	~PowerUpBase();

	virtual void Draw();
	virtual void SetPos(const Matrix& _pos);

protected:
	GraphicsObject_TextureFlat* pGObj_PowerUp;
	Matrix PowerUpScale;
	Matrix PURotTrans;
};

#endif _PowerUpBase