//IceBlock.cpp
//MM 2026

#include "IceBlock.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

#include "../../TitanEngine Files/Collision/Visualizer/Visualizer.h"
#include "../../TitanEngine Files/Collision/Visualizer/Colors.h"
#include "Bullet/Bullet.h"

IceBlock::IceBlock()
{
	pGObj_IceBlock = new GraphicsObject_TextureFlat(ModelManager::getDefCube(), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pIceText"));

	setScale(10.0f, 10.0f, 10.0f);
	IceBlockRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0.0f, 10.0f, 25.0f);
	Matrix tmp = IceBlockScale * IceBlockRotTrans;
	pGObj_IceBlock->SetWorld(tmp);

	SubmitEntry();
	SetCollidableGroup<IceBlock>();
	SubmitCollisionRegistration();

	setColliderModel(pGObj_IceBlock->getModel(), VOLUME_TYPE::BSPHERE);
	UpdateCollisionData(pGObj_IceBlock->getWorld());
	//SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 2.5f);
}

void IceBlock::SceneEntry()
{
	SubmitUpdateRegistration();
	SubmitDrawRegistration();
}

void IceBlock::setScale(float _xFactor, float _yFactor, float _zFactor)
{
	IceBlockScale.set(SCALE, _xFactor, _yFactor, _zFactor);
	Matrix tmp = IceBlockScale * IceBlockRotTrans;
	pGObj_IceBlock->SetWorld(tmp);
}

void IceBlock::setPos(float _xFactor, float _yFactor, float _zFactor)
{
	IceBlockRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, _xFactor, _yFactor, _zFactor);
	Matrix tmp = IceBlockScale * IceBlockRotTrans;
	pGObj_IceBlock->SetWorld(tmp);
	UpdateCollisionData(pGObj_IceBlock->getWorld());
	//temp - check if it's right
	//Vect cubeCen = getBSphere().getCenter();
	//DebugMsg::out("IceBlock BS Location: %f, %f, %f\n", cubeCen.X(), cubeCen.Y(), cubeCen.Z());
}

void IceBlock::setRotY(float rotFactor)
{
	IceBlockRotTrans = Matrix(ROT_Y, rotFactor) * IceBlockRotTrans;
	Matrix tmp = IceBlockScale * IceBlockRotTrans;
	pGObj_IceBlock->SetWorld(tmp);
	UpdateCollisionData(pGObj_IceBlock->getWorld());
}

void IceBlock::Collision(Bullet* _b)
{
	if (_b->getCurrType() == Bullet::BULLET_TYPE::FIRE)
	{
		SceneExit();
	}
}

IceBlock::~IceBlock()
{
	SubmitExit();
	delete pGObj_IceBlock;
}

void IceBlock::SceneExit()
{
	SubmitUpdateDeregistration();
	SubmitDrawDeregistration();
	SubmitCollisionDeregistration();
}

void IceBlock::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_IceBlock->Render(pCam3D);
	//Visualizer::showBSphere(getBSphere(), Colors::Red);
}

