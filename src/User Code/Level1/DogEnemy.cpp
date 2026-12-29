//DogEnemy.cpp
//MM 2026

#include "DogEnemy.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

#include "../../TitanEngine Files/Collision/Visualizer/Visualizer.h"
#include "../../TitanEngine Files/Collision/Visualizer/Colors.h"
#include "../../TitanEngine Files/Audio Library/AudioManager.h"
#include "EnemyManager.h"
#include "../DemoGame/Tank.h"

DogEnemy::DogEnemy()
{
	pGObj_DogEnemy = new GraphicsObject_TextureFlat(ModelManager::getModel("pDogTmp"), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pEnemyText"));

	setScale(1.0f, 1.0f, 1.0f);
	DogEnemyScale = Matrix(SCALE, 10.0f, 10.0f, 10.0f);
	DogEnemyRotTrans = Matrix(ROT_Z, 90.0f) * Matrix(TRANS, xLoc, 6.0f, zLoc);
	Matrix tmp = DogEnemyScale * DogEnemyRotTrans;
	pGObj_DogEnemy->SetWorld(tmp);

	//spookySound = new SoundEffect("spookywind.wav");
	//barkSound = AudioManager::GetSoundEffect("barkSound");
	//barkSound->ChangeVolume(15.0f);
	//barkSound->SetSoundPosition(DogEnemyRotTrans.get(ROW_3));
	//barkSound->SetSoundVelocity(Vect(50.0f, 0.0f, 0.0f));
	//barkSound->SetSoundDoppler(2.0f);
	SubmitEntry();
}

void DogEnemy::SceneEntry()
{
	SubmitUpdateRegistration();
	SubmitDrawRegistration();

	SetCollidableGroup<DogEnemy>();
	SubmitCollisionRegistration();
	setColliderModel(pGObj_DogEnemy->getModel(), VOLUME_TYPE::BSPHERE);
	UpdateCollisionData(pGObj_DogEnemy->getWorld());
}

void DogEnemy::setScale(float _xFactor, float _yFactor, float _zFactor)
{
	DogEnemyScale.set(SCALE, _xFactor, _yFactor, _zFactor);
	Matrix tmp = DogEnemyScale * DogEnemyRotTrans;
	pGObj_DogEnemy->SetWorld(tmp);
}

void DogEnemy::setPos(float _xFactor, float _yFactor, float _zFactor)
{
	xLoc = _xFactor;
	zLoc = _zFactor;

	DogEnemyRotTrans = Matrix(ROT_Y, -180.0f) * Matrix(TRANS, xLoc, _yFactor, zLoc);
	Matrix tmp = DogEnemyScale * DogEnemyRotTrans;

	pGObj_DogEnemy->SetWorld(tmp);
	//barkSound->SetSoundPosition(tmp.get(ROW_3));
	//UpdateCollisionData(pGObj_DogEnemy->getWorld());
}

void DogEnemy::SceneExit()
{
	//barkSound->Stop();
	enemyManager->removeDog();
	SubmitUpdateDeregistration();
	SubmitDrawDeregistration();
	SubmitCollisionDeregistration();
}

DogEnemy::~DogEnemy()
{
	delete pGObj_DogEnemy;
}

void DogEnemy::Collision(Tank*)
{
	//barkSound->Stop();
	SubmitExit();
}

void DogEnemy::Collision(Bullet*)
{
	//barkSound->Stop();
	SubmitExit();
}

bool DogEnemy::DetectPlayer()
{
	Vect skullPos = DogEnemyRotTrans.get(ROW_3);

	Vect dist = pTank->getTankLoc().get(ROW_3) - skullPos;

	float detectionRange = 75.0f;

	//first check, is player even in range of detection
	if (dist.mag() > detectionRange)
	{
		return false;
	}

	Vect forward = DogEnemyRotTrans.get(ROW_0);

	//normalize both
	dist.norm();
	forward.norm();

	float dot = forward.dot(dist);

	//45 degrees in float form
	float coneThresh = 0.707f;

	return dot >= coneThresh;
}

void DogEnemy::FacePlayer()
{
	//same math as DetectPlayer
	Vect skullPos = DogEnemyRotTrans.get(ROW_3);

	Vect dist = pTank->getTankLoc().get(ROW_3) - skullPos;

	dist.Y() = 0.0f;
	dist.norm();

	Vect forward = DogEnemyRotTrans.get(ROW_0);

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

	DogEnemyRotTrans = rotMat * DogEnemyRotTrans;
}

void DogEnemy::FollowPlayer()
{
	Vect dogPos = DogEnemyRotTrans.get(ROW_3);
	Vect tankPos = pTank->getTankLoc().get(ROW_3);

	Vect dir = tankPos - dogPos;
	dir.Y() = 0.0f;
	dir.norm();

	float speed = 0.25f;
	dogPos += dir * speed;
	DogEnemyRotTrans = Matrix(TRANS, dogPos.X(), dogPos.Y(), dogPos.Z());
}

void DogEnemy::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_DogEnemy->Render(pCam3D);
	//Visualizer::ShowCollisionVolume(getCollVolume(), Colors::Green);
}

void DogEnemy::Update()
{
	//***MOVEMENT TOGGLE - OFF FOR NOW***
	//Move();
	if (DetectPlayer() == true)
	{
		FacePlayer();
		FollowPlayer();
		//DebugMsg::out("I SEE YOU!!!!\n");
	}
	else
	{
		//DebugMsg::out("I DON'T SEE YOU!!!\n");
	}

	//if (barkTimerCurrent >= barkTimerGoal)
	//{
	//	barkTimerCurrent = 0;
	//	barkSound->Play();
	//}
	//barkTimerCurrent++;
	Matrix world = DogEnemyScale * DogEnemyRotTrans;
	pGObj_DogEnemy->SetWorld(world);
	//barkSound->SetSoundPosition(world.get(ROW_3));
	UpdateCollisionData(pGObj_DogEnemy->getWorld());
}

