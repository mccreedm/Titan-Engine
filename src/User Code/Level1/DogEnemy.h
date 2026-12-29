//DogEnemy
//MM 2026

#ifndef _DogEnemy
#define _DogEnemy

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class Tank;
class Bullet;
class GraphicsObject_TextureFlat;
class SoundEffect;
class EnemyManager;
class BulletPool;

class DogEnemy : public GameObject
{
public:
	DogEnemy();
	DogEnemy(const DogEnemy&) = delete; //none for now
	DogEnemy& operator=(const DogEnemy&) = delete;
	~DogEnemy();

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
	void FollowPlayer();
	void SetTankPtr(Tank* _nT) { pTank = _nT; }
	const Matrix getDogLoc() { return DogEnemyScale * DogEnemyRotTrans; }

	//collisions
	void Collision(Tank*);
	void Collision(Bullet*);

private:
	GraphicsObject_TextureFlat* pGObj_DogEnemy;
	Matrix DogEnemyScale;
	Matrix DogEnemyRotTrans;
	float xLoc = 0.0f;
	float zLoc = 20.0f;
	float xMove = 0.5f;
	//SoundEffect* barkSound = nullptr;
	EnemyManager* enemyManager = nullptr;
	Tank* pTank;
	int barkTimerCurrent = 0;
	int barkTimerGoal = 180;
};
#endif _DogEnemy