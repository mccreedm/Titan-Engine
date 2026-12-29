//SkullEnemy.cpp
//MM 2026

#include "SkullEnemy.h"
#include "../../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"
#include "../../Level1/EnemyManager.h"
#include "../Bullet/BulletPool.h"
#include "../Bullet/Bullet.h"
		  
#include "../../../TitanEngine Files/Collision/Visualizer/Visualizer.h"
#include "../../../TitanEngine Files/Collision/Visualizer/Colors.h"
#include "../../../TitanEngine Files/Audio Library/AudioManager.h"
#include "../Tank.h"

SkullEnemy::SkullEnemy()
{
	pGObj_SkullEnemy = new GraphicsObject_TextureFlat(ModelManager::getModel("pSkullTmp"), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pSkullText"));

	setScale(1.0f, 1.0f, 1.0f);
	SkullEnemyRotTrans = Matrix(ROT_Y, 135.0f) * Matrix(TRANS, xLoc, 5.0f, zLoc);
	Matrix tmp = SkullEnemyScale * SkullEnemyRotTrans;
	pGObj_SkullEnemy->SetWorld(tmp);

	//spookySound = new SoundEffect("spookywind.wav");
	spookySound = AudioManager::GetSoundEffect("SkeletonMusic");
	spookySound->ChangeVolume(7.15f);
	spookySound->SetSoundPosition(SkullEnemyRotTrans.get(ROW_3));
	spookySound->SetSoundVelocity(Vect(50.0f, 0.0f, 0.0f));
	spookySound->SetSoundDoppler(2.0f);
	spookySound->LoopingOn();
	spookySound->Play();

	SubmitEntry();
}

void SkullEnemy::SceneEntry()
{
	SubmitUpdateRegistration();
	SubmitDrawRegistration();

	SetCollidableGroup<SkullEnemy>();
	SubmitCollisionRegistration();
	setColliderModel(pGObj_SkullEnemy->getModel(), VOLUME_TYPE::BSPHERE);
	UpdateCollisionData(pGObj_SkullEnemy->getWorld());
}

void SkullEnemy::setScale(float _xFactor, float _yFactor, float _zFactor)
{
	SkullEnemyScale.set(SCALE, _xFactor, _yFactor, _zFactor);
	Matrix tmp = SkullEnemyScale * SkullEnemyRotTrans;
	pGObj_SkullEnemy->SetWorld(tmp);
}

void SkullEnemy::setPos(float _xFactor, float _yFactor, float _zFactor)
{
	xLoc = _xFactor;
	zLoc = _zFactor;

	SkullEnemyRotTrans = Matrix(ROT_Y, 135.0f) * Matrix(TRANS, xLoc, _yFactor, zLoc);
	Matrix tmp = SkullEnemyScale * SkullEnemyRotTrans;

	pGObj_SkullEnemy->SetWorld(tmp);
	spookySound->SetSoundPosition(tmp.get(ROW_3));
	//UpdateCollisionData(pGObj_SkullEnemy->getWorld());
}

void SkullEnemy::SceneExit()
{
	spookySound->Stop();
	enemyManager->removeSkull();
	SubmitUpdateDeregistration();
	SubmitDrawDeregistration();
	SubmitCollisionDeregistration();
}

SkullEnemy::~SkullEnemy()
{
	//SubmitExit();
	delete pGObj_SkullEnemy;
	//spookySound->Uninit();
	//delete spookySound;
}

void SkullEnemy::Collision(Tank*)
{
	spookySound->Stop();
	SubmitExit();
}

void SkullEnemy::Collision(Bullet*)
{
	//spookySound->Stop();
	SubmitExit();
}

void SkullEnemy::Collision(SkullEnemy*)
{
	SubmitExit();
}

bool SkullEnemy::DetectPlayer()
{
	Vect skullPos = SkullEnemyRotTrans.get(ROW_3);

	Vect dist = pTank->getTankLoc().get(ROW_3) - skullPos;

	float detectionRange = 75.0f;
	
	//first check, is player even in range of detection
	if (dist.mag() > detectionRange)
	{
		return false;
	}

	Vect forward = SkullEnemyRotTrans.get(ROW_2);

	//normalize both
	dist.norm();
	forward.norm();

	float dot = forward.dot(dist);

	//45 degrees in float form
	float coneThresh = 0.707f;

	return dot >= coneThresh;
}

void SkullEnemy::FacePlayer()
{
	//same math as DetectPlayer
	Vect skullPos = SkullEnemyRotTrans.get(ROW_3);

	Vect dist = pTank->getTankLoc().get(ROW_3) - skullPos;

	dist.Y() = 0.0f;
	dist.norm();

	Vect forward = SkullEnemyRotTrans.get(ROW_2);

	float dot = forward.dot(dist);

	//Now we find the cross product and angle
	Vect cross = forward.cross(dist);

	//Angle in radians
	float angle = acosf(dot);

	//Signed Angle
	//If Cross Product < 0 then player is on left, so *-1
	//Else player is on right, so 1.0f
	float sign = (cross.Y() < 0) ? -1.0f : 1.0f;

	//This is how much to rotate by
	float rotY = angle * sign;

	Matrix rotMat(ROT_Y, rotY);

	SkullEnemyRotTrans = rotMat * SkullEnemyRotTrans;
}

void SkullEnemy::Fire()
{
	skelePool->getBullet(SkullEnemyRotTrans);
}

void SkullEnemy::Move()
{
	if (std::abs(xLoc) == 50.0f) xMove *= -1;
	xLoc += xMove;
	SkullEnemyRotTrans = Matrix(TRANS, xLoc, 10.0f, zLoc);
	spookySound->SetSoundPosition(SkullEnemyRotTrans.get(ROW_3));
}

void SkullEnemy::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_SkullEnemy->Render(pCam3D);
	//Visualizer::ShowCollisionVolume(getCollVolume(), Colors::Red);
}

void SkullEnemy::Update()
{
	//***MOVEMENT TOGGLE - OFF FOR NOW***
	//Move();
	if (DetectPlayer() == true)
	{
		FacePlayer();
		if (coolCurr >= coolTimer)
		{
			coolCurr = 0;
			Fire();
		}
		coolCurr++;
		//DebugMsg::out("I SEE YOU!!!!\n");
	}
	else
	{
		//DebugMsg::out("I DON'T SEE YOU!!!\n");
	}
	Matrix world = SkullEnemyScale * SkullEnemyRotTrans;
	pGObj_SkullEnemy->SetWorld(world);
	spookySound->SetSoundPosition(world.get(ROW_3));
	//spookySound->Play();
	UpdateCollisionData(pGObj_SkullEnemy->getWorld());
}

