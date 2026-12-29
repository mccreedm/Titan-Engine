//Tank
//MM 2026

#ifndef _Tank
#define _Tank

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class Cube;
class IceBlock;
class LifeBeacon;
class SkullEnemy;
class DogEnemy;
class Diamond;
class Crusher;
class BulletPool;
class Bullet;
class HUD;
class SoundEffect;
class GrassTerrain;
class IceTerrain;
class LavaTerrain;
class NormalTerrain;
class ElectricPowerUp;
class FirePowerUp;
class TerrainClass;

class GraphicsObject_TextureFlat; 
class GraphicsObject_ColorNoTexture; 

class Tank : public GameObject
{
public:
	Tank();
	Tank(const Tank&) = delete; //none for now
	Tank& operator=(const Tank&) = delete;
	~Tank();

	virtual void Draw();
	virtual void Update();
	virtual void KeyPressed(AZUL_KEY _k);

	void SceneEntry();
	void SceneExit();
	void UpdateCamera(Camera* pCam3D);

	void LoadGameOverScreen();
	void SetHUD(HUD* _h) { hudPtr = _h; }
	void setBPool(BulletPool* _bP) { bPool = _bP; }
	const Matrix getTankLoc() { return TankScale * TankRotTrans; }
	void Fire();

	void Collision(Cube*);
	void Collision(IceBlock*);
	void Collision(SkullEnemy*);
	void Collision(DogEnemy*);
	void Collision(Bullet*);
	void Collision(Diamond*);
	void Collision(Crusher*);
	void Collision(FirePowerUp*);
	void Collision(ElectricPowerUp*);
	void Collision(GrassTerrain*);
	void Collision(NormalTerrain*);
	void Collision(LavaTerrain*);
	void Collision(IceTerrain*);
	void Collision(LifeBeacon*) {};
	void CollisionTerrain() { DebugMsg::out("Tank/Terrain collision\n"); }

	void setTerrain(TerrainClass* _t) { pTerr = _t; }

	enum Status
	{
		NORMAL,
		SLOWED,
		SPEEDY
	};

private:
	GraphicsObject_TextureLight* pGObj_Tank;

	Vect LightColor = Vect(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos = Vect(1.0f, 1.0f, 1.0f, 1.0f);
	Vect Blue = Vect(0.0f, 0.0f, 1.0f, 1.0f);

	Matrix TankScale;
	Matrix TankRotTrans;
	Matrix TankPrevPos;
	const float ShipTransNormalSpeed = 1.0f;
	const float ShipTransGrassSpeed = 0.3f;
	const float ShipTransIceSpeed = 2.5f;
	const float ShipRotAng = .05f;
	BulletPool* bPool;
	HUD* hudPtr = nullptr;
	SoundEffect* pBulletSound;
	Status currStatus = NORMAL;
	TerrainClass* pTerr = nullptr;
};
#endif _Tank