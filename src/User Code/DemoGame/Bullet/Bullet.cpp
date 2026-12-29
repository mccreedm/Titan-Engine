//Bullet.cpp
//MM 2026

#include "Bullet.h"
#include "BulletPool.h"
#include "../../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"
#include "../HUD/HUD.h"
#include "../IceBlock.h"
#include "../../../TitanEngine Files/Collision/Visualizer/Visualizer.h"
#include "../../../TitanEngine Files/Collision/Visualizer/Colors.h"

Bullet::Bullet()
{
	pGObj_Bullet = new GraphicsObject_TextureFlat(ModelManager::getModel("pBulletTmp"), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pBulletText"));
}

void Bullet::Initialize(const Matrix& tankLoc)
{
	BulletScale.set(SCALE, 0.5f, 0.5f, 0.5f);

	//normalize it so it's facing the right direction
	pos = tankLoc.get(ROW_3);

	Vect fwd = tankLoc.get(ROW_2);
	fwd.norm();

	float spawnOffset = 2.5f;
	
	pos += fwd * spawnOffset;

	velocity = fwd * speed;

	Matrix tmp = BulletScale * Matrix(TRANS, pos);
	pGObj_Bullet->SetWorld(tmp);
	isActive = true;

	SubmitEntry();
}

void Bullet::SceneEntry()
{
	SubmitUpdateRegistration();
	SubmitDrawRegistration();
	SetCollidableGroup<Bullet>();
	SubmitCollisionRegistration();

	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 0.5f);

	setColliderModel(pGObj_Bullet->getModel(), VOLUME_TYPE::BSPHERE);
	UpdateCollisionData(pGObj_Bullet->getWorld());
}

void Bullet::Alarm0()
{
	SubmitExit();
}

void Bullet::changeType(BULLET_TYPE t)
{
	if (currType == t) return;
	switch (t)
	{
	case BULLET_TYPE::NORMAL:
		speed = 10.0f;
		break;
	case BULLET_TYPE::FIRE:
		speed = 15.0f;
		break;
	case BULLET_TYPE::ELECTRIC:
		speed = 3.0f;
		BulletScale.set(SCALE, 0.5f, 0.5f, 0.5f);
		Matrix tmp = BulletScale * BulletRotTrans;
		pGObj_Bullet->SetWorld(tmp);
	}
	currType = t;
}

void Bullet::SceneExit()
{
	if (isActive)
	{
		SubmitUpdateDeregistration();
		SubmitDrawDeregistration();
		SubmitCollisionDeregistration();
		velocity = Vect(0, 0, 0);
		isActive = false;
		bPool->returnBullet(this);
	}
}

void Bullet::Update()
{
	pos += velocity;
	//Matrix inc = Matrix(TRANS, initPos);
	Matrix world = BulletScale *  Matrix(TRANS, pos);
	pGObj_Bullet->SetWorld(world);
	UpdateCollisionData(world);
	Visualizer::ShowCollisionVolume(getCollVolume(), Colors::Red);
}

void Bullet::Collision(SkullEnemy*)
{
	SubmitAlarmDeregistration(AlarmableManager::AlarmNo::ALARM0); //we beat the alarm to the punch so deregister it here
	pHUD->updateScore(100);
	SubmitExit();
}

void Bullet::Collision(DogEnemy*)
{
	SubmitAlarmDeregistration(AlarmableManager::AlarmNo::ALARM0); //we beat the alarm to the punch so deregister it here
	pHUD->updateScore(100);
	SubmitExit();
}

void Bullet::Collision(Tank*)
{
	SubmitAlarmDeregistration(AlarmableManager::AlarmNo::ALARM0); //we beat the alarm to the punch so deregister it here
	SubmitExit();
}

void Bullet::Collision(IceBlock*)
{
	if (currType == BULLET_TYPE::FIRE)
	{
		pHUD->updateScore(25);
	}
	SubmitAlarmDeregistration(AlarmableManager::AlarmNo::ALARM0); //we beat the alarm to the punch so deregister it here
	SubmitExit();
}

Bullet::~Bullet()
{
	delete pGObj_Bullet;
}

void Bullet::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Bullet->Render(pCam3D);
}

