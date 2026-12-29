//Bullet
//MM 2026

#ifndef _Bullet
#define _Bullet

//includes
#include "../../../TitanEngine Files/GameObject/GameObject.h"
#include "../../../TitanEngine Files/Titan.h"

class SkullEnemy;
class DogEnemy;
class IceBlock;
class BulletPool;
class HUD;
class GraphicsObject_TextureFlat;

class Bullet : public GameObject
{
public:
	Bullet();
	Bullet(const Bullet&) = delete; //none for now
	Bullet& operator=(const Bullet&) = delete;
	~Bullet();

	virtual void Draw();
	virtual void Update();
	virtual void SceneEntry();
	virtual void SceneExit();
	void Initialize(const Matrix& tankLoc);

	void Collision(SkullEnemy*);
	void Collision(DogEnemy*);
	void Collision(IceBlock*);
	void Collision(Tank*);
	void SetPool(BulletPool* _b) { bPool = _b; }
	void setHUDPtr(HUD* _h) { pHUD = _h; }
	void Alarm0();

	enum BULLET_TYPE
	{
		FIRE,
		ELECTRIC,
		NORMAL
	};

	void changeType(BULLET_TYPE t);
	BULLET_TYPE getCurrType() const { return currType; }

private:
	GraphicsObject_TextureFlat* pGObj_Bullet;
	Matrix BulletScale;
	Matrix BulletRotTrans;
	Vect velocity;
	Vect pos;
	float speed = 10.0f;
	HUD* pHUD;
	BulletPool* bPool;
	bool isActive = false;
	BULLET_TYPE currType = NORMAL;
};
#endif _Bullet