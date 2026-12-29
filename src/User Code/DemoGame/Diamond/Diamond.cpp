//Diamond.cpp
//MM 2026

#include "Diamond.h"
#include "../../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"

//scene switch
//#include "../Level2.h"

Diamond::Diamond()
{
	pGObj_Diamond = new GraphicsObject_TextureFlat(ModelManager::getModel("pDiamondTmp"), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pHouseText"));

	setScale(10.0f, 10.0f, 10.0f);
	DiamondRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, 10.0f, 0);
	Matrix tmp = DiamondScale * DiamondRotTrans;
	pGObj_Diamond->SetWorld(tmp);

	SubmitEntry();
	SetCollidableGroup<Diamond>();
	SubmitCollisionRegistration();

	setColliderModel(pGObj_Diamond->getModel(), VOLUME_TYPE::BSPHERE);
	UpdateCollisionData(pGObj_Diamond->getWorld());
}

void Diamond::SceneEntry()
{
	SubmitUpdateRegistration();
	SubmitDrawRegistration();
}

void Diamond::SceneExit()
{
	SubmitUpdateDeregistration();
	SubmitDrawDeregistration();
	SubmitCollisionDeregistration();
}

void Diamond::setScale(float _xFactor, float _yFactor, float _zFactor)
{
	DiamondScale.set(SCALE, _xFactor, _yFactor, _zFactor);
	Matrix tmp = DiamondScale * DiamondRotTrans;
	pGObj_Diamond->SetWorld(tmp);
}

void Diamond::setPos(float _xFactor, float _yFactor, float _zFactor)
{
	DiamondRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, _xFactor, _yFactor, _zFactor);
	Matrix tmp = DiamondScale * DiamondRotTrans;
	pGObj_Diamond->SetWorld(tmp);
	UpdateCollisionData(pGObj_Diamond->getWorld());
}

Diamond::~Diamond()
{
	SubmitExit();
	delete pGObj_Diamond;
}

void Diamond::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Diamond->Render(pCam3D);
}

void Diamond::Appear()
{
	setPos(-25.0f, 5.0f, -25.0f);
}

void Diamond::Collision(Tank*)
{
	SubmitExit();
	//SceneManager::SetNextScene(new Level2);
}

