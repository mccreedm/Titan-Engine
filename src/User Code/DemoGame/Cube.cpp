//Cube.cpp
//MM 2026

#include "Cube.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

#include "../../TitanEngine Files/Collision/Visualizer/Visualizer.h"
#include "../../TitanEngine Files/Collision/Visualizer/Colors.h"

Cube::Cube()
{
	pGObj_Cube = new GraphicsObject_TextureFlat(ModelManager::getDefCube(), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pCubeText"));

	setScale(10.0f, 10.0f, 10.0f);
	CubeRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, 10.0f, 0);
	Matrix tmp = CubeScale * CubeRotTrans;
	pGObj_Cube->SetWorld(tmp);

	SubmitEntry();
	SetCollidableGroup<Cube>();
	SubmitCollisionRegistration();

	setColliderModel(pGObj_Cube->getModel(), VOLUME_TYPE::BSPHERE);
	UpdateCollisionData(pGObj_Cube->getWorld());
	//SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 2.5f);
}

void Cube::SceneEntry()
{
	SubmitUpdateRegistration();
	SubmitDrawRegistration();
}

void Cube::setScale(float _xFactor, float _yFactor, float _zFactor)
{
	CubeScale.set(SCALE, _xFactor, _yFactor, _zFactor);
	Matrix tmp = CubeScale * CubeRotTrans;
	pGObj_Cube->SetWorld(tmp);
}

void Cube::setPos(float _xFactor, float _yFactor, float _zFactor)
{
	CubeRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, _xFactor, _yFactor, _zFactor);
	Matrix tmp = CubeScale * CubeRotTrans;
	pGObj_Cube->SetWorld(tmp);
	UpdateCollisionData(pGObj_Cube->getWorld());
	//temp - check if it's right
	//Vect cubeCen = getBSphere().getCenter();
	//DebugMsg::out("Cube BS Location: %f, %f, %f\n", cubeCen.X(), cubeCen.Y(), cubeCen.Z());
}

void Cube::setRotY(float rotFactor)
{
	CubeRotTrans = Matrix(ROT_Y, rotFactor) * CubeRotTrans;
	Matrix tmp = CubeScale * CubeRotTrans;
	pGObj_Cube->SetWorld(tmp);
	UpdateCollisionData(pGObj_Cube->getWorld());
}

Cube::~Cube()
{
	SubmitExit();
	delete pGObj_Cube;
}

void Cube::SceneExit()
{
	SubmitUpdateDeregistration();
	SubmitDrawDeregistration();
	SubmitCollisionDeregistration();
}

void Cube::Alarm0()
{
	DebugMsg::out("Alarm 0 Triggered\n");
	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM2, 10.0f);
}

void Cube::Alarm2()
{
	DebugMsg::out("Alarm 2 Triggered\n");
	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 3.5f);
}


void Cube::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Cube->Render(pCam3D);
	//Visualizer::showBSphere(getBSphere(), Colors::Red);
}

