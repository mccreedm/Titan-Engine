//WorldPlane.cpp
//MM 2026

#include "WorldPlane.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

WorldPlane::WorldPlane()
{
	pGObj_Plane = new GraphicsObject_TextureFlat(ModelManager::getModel("pModelPlane"), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pTextPlane"));
	pGObj_Axis = new GraphicsObject_ColorNoTexture(ModelManager::getModel("pModelAxis"), ShaderManager::getShaderObj("pShaderObject_colorNoTexture"));
	
	Matrix world = Matrix(IDENTITY);
	pGObj_Plane->SetWorld(world);
	//world = Matrix(SCALE, 400, 400, 400);
	world = Matrix(IDENTITY);
	pGObj_Axis->SetWorld(world);

	SubmitEntry();
	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 2.5f);
}

void WorldPlane::SceneEntry()
{
	SubmitUpdateRegistration();
	SubmitDrawRegistration();
}

WorldPlane::~WorldPlane()
{
	SubmitUpdateDeregistration();
	SubmitDrawDeregistration();
	delete pGObj_Plane;
	delete pGObj_Axis;
}

void WorldPlane::Alarm0()
{
	DebugMsg::out("Alarm 0 Triggered\n");
	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM2, 10.0f);
}

void WorldPlane::Alarm2()
{
	DebugMsg::out("Alarm 2 Triggered\n");
	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 3.5f);
}


void WorldPlane::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Plane->Render(pCam3D);
	pGObj_Axis->Render(pCam3D);
}

