//Enemy.cpp
//MM 2026

#include "Enemy.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

Enemy::Enemy()
{
	pGObj_Enemy = new GraphicsObject_TextureLight(ModelManager::getModel("pEnemyTmp"), ShaderManager::getShaderObj("pShaderObject_textureLight"), TextureManager::getTexture("pEnemyText"), LightColor, LightPos);

	EnemyScale.set(SCALE, 3.0f, 3.0f, 3.0f);
	EnemyRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, currHeight, 0);
	Matrix tmp = EnemyScale * EnemyRotTrans;
	pGObj_Enemy->SetWorld(tmp);

	SetCollidableGroup<Enemy>();
	SubmitCollisionRegistration();

	SubmitEntry();
}

void Enemy::SceneEntry()
{
	SubmitDrawRegistration();
	SubmitUpdateRegistration();
	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM1, 2.5f);
	currHeight = 1.0f;
	EnemyRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, currHeight, 0);
	Matrix tmp = EnemyScale * EnemyRotTrans;
	pGObj_Enemy->SetWorld(tmp);
}

void Enemy::SceneExit()
{
	DebugMsg::out("Hey!!! SceneExit triggered!!!! ONLY ONCE!!!\n");
}

Enemy::~Enemy()
{
	SubmitDrawDeregistration();
	SubmitUpdateDeregistration();
	SubmitCollisionDeregistration();

	delete pGObj_Enemy;
}

void Enemy::Alarm1()
{
	DebugMsg::out("Enemy Alarm 1 Triggered\n");
	if (currHeight == minHeight || currHeight == maxHeight) EnemyTransSpeed *= -1; //reverse
	currHeight += EnemyTransSpeed * 5;
	EnemyRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, currHeight, 0);
	Matrix tmp = EnemyScale * EnemyRotTrans;
	pGObj_Enemy->SetWorld(tmp);
	//submit exit twice here - to show that once it goes off once, it WON'T go off again. check the output!
	SubmitExit();
	SubmitExit();
}

void Enemy::setPos(float _xFactor, float _yFactor, float _zFactor)
{
	EnemyRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, _xFactor, _yFactor, _zFactor);
	Matrix tmp = EnemyScale * EnemyRotTrans;
	pGObj_Enemy->SetWorld(tmp);
}

void Enemy::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Enemy->Render(pCam3D);
}

void Enemy::Update()
{
	//moved to alarm
}

