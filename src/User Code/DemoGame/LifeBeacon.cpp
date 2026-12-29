//LifeBeacon.cpp
//MM 2026

#include "LifeBeacon.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"
#include "UFO.h"
#include "Diamond/Diamond.h"
#include "../../TitanEngine Files/Collision/Visualizer/Visualizer.h"
#include "../../TitanEngine Files/Collision/Visualizer/Colors.h"

LifeBeacon::LifeBeacon()
{
	pGObj_LifeBeacon = new GraphicsObject_TextureFlat(ModelManager::getDefCube(), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pLifeBeaconText"));

	setScale(3.0f, 3.0f, 3.0f);
	LifeBeaconRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0.0f, 2.5f, 75.0f);
	Matrix tmp = LifeBeaconScale * LifeBeaconRotTrans;
	pGObj_LifeBeacon->SetWorld(tmp);

	SubmitEntry();
}

void LifeBeacon::SceneEntry()
{
	SubmitUpdateRegistration();
	SubmitDrawRegistration();
	SetCollidableGroup<LifeBeacon>();
	SubmitCollisionRegistration();
	setColliderModel(pGObj_LifeBeacon->getModel(), VOLUME_TYPE::BSPHERE);
	UpdateCollisionData(pGObj_LifeBeacon->getWorld());
}

void LifeBeacon::setScale(float _xFactor, float _yFactor, float _zFactor)
{
	LifeBeaconScale.set(SCALE, _xFactor, _yFactor, _zFactor);
	Matrix tmp = LifeBeaconScale * LifeBeaconRotTrans;
	pGObj_LifeBeacon->SetWorld(tmp);
}

void LifeBeacon::setPos(float _xFactor, float _yFactor, float _zFactor)
{
	LifeBeaconRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, _xFactor, _yFactor, _zFactor);
	Matrix tmp = LifeBeaconScale * LifeBeaconRotTrans;
	pGObj_LifeBeacon->SetWorld(tmp);
	UpdateCollisionData(pGObj_LifeBeacon->getWorld());
}

void LifeBeacon::SceneExit()
{
	SubmitUpdateDeregistration();
	SubmitDrawDeregistration();
	SubmitCollisionDeregistration();
}

LifeBeacon::~LifeBeacon()
{
	SubmitExit();
	delete pGObj_LifeBeacon;
}

void LifeBeacon::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_LifeBeacon->Render(pCam3D);
	//Visualizer::showBSphere(getBSphere(), Colors::Green);
}

void LifeBeacon::Collision(Tank*)
{
	pUFO->SubmitExit();
	pDiamond->Appear();
	SubmitExit();
}

