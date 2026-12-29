//SkullEnemy
//MM 2026

#ifndef _SkullEnemy
#define _SkullEnemy

//includes
#include "../../../TitanEngine Files/GameObject/GameObject.h"
#include "../../../TitanEngine Files/Titan.h"

class Tank;
class Bullet;
class GraphicsObject_TextureFlat; 
class EnemyManager;
class SoundEffect;
class BulletPool;

class SkullEnemy : public GameObject
{
public:
	SkullEnemy();
	SkullEnemy(const SkullEnemy&) = delete; //none for now
	SkullEnemy& operator=(const SkullEnemy&) = delete;
	~SkullEnemy();

	void SceneEntry();
	void SceneExit();

	virtual void Draw();
	virtual void Update();

	void setScale(float _xFactor, float _yFactor, float _zFactor);
	void setPos(float _xFactor, float _yFactor, float _zFactor);
	void setEM(EnemyManager* _em) { enemyManager = _em; }
	
	//detection system
	bool DetectPlayer();
	void FacePlayer();
	void SetTankPtr(Tank* _nT) { pTank = _nT; }

	//bullet system
	void setBPool(BulletPool* _bP) { skelePool = _bP; }
	const Matrix getSkullLoc() { return SkullEnemyScale * SkullEnemyRotTrans; }
	void Fire();
	void Move();

	//collisions
	void Collision(Tank*);
	void Collision(Bullet*);
	void Collision(SkullEnemy*);

private:
	GraphicsObject_TextureFlat* pGObj_SkullEnemy;
	Matrix SkullEnemyScale;
	Matrix SkullEnemyRotTrans;
	float xLoc = 0.0f;
	float zLoc = 20.0f;
	float xMove = 0.5f;
	EnemyManager* enemyManager = nullptr;
	SoundEffect* spookySound = nullptr;
	BulletPool* skelePool = nullptr;
	Tank* pTank;
	int coolCurr = 0;
	int coolTimer = 90;
};
#endif _SkullEnemy