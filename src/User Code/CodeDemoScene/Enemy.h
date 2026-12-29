//Enemy
//MM 2026

#ifndef _Enemy
#define _Enemy

//includes
#include "../../TitanEngine Files/GameObject/GameObject.h"
#include "../../TitanEngine Files/Titan.h"

class House;

class GraphicsObject_TextureFlat; //this is what the plane is so let's forward dec it
class GraphicsObject_ColorNoTexture;  //this is what the axis is so let's forward dec it

class Enemy : public GameObject
{
public:
	Enemy();
	Enemy(const Enemy&) = delete; //none for now
	Enemy& operator=(const Enemy&) = delete;
	~Enemy();

	virtual void Draw();
	virtual void Update();
	virtual void Alarm1();
	virtual void SceneEntry();
	virtual void SceneExit();

	void setPos(float _xFactor, float _yFactor, float _zFactor);

	void Collision(House*) { DebugMsg::out("COLLISION: Enemy Collision With House\n"); }
	void Collision(Enemy*) { DebugMsg::out("SELF COLLISION: Enemy Collision With Enemy\n"); }

private:
	GraphicsObject_TextureLight* pGObj_Enemy;

	Vect LightColor = Vect(1.50f, 1.50f, 1.50f, 1.0f);
	Vect LightPos = Vect(1.0f, 1.0f, 1.0f, 1.0f);
	Vect Blue = Vect(0.0f, 0.0f, 1.0f, 1.0f);

	Matrix EnemyScale;
	Matrix EnemyRotTrans;
	float EnemyTransSpeed = 3;
	const float EnemyRotAng = .05f;
	bool BsphereToggle = false;
	
	float maxHeight = 25.0f;
	float minHeight = 5.0f;
	float currHeight = 10.0f;
};
#endif _Frigate