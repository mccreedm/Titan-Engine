//BattleFloor.cpp
//MM 2026

#include "BattleFloor.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

BattleFloor::BattleFloor()
{
	pGObj_Plane = new GraphicsObject_TextureFlat(ModelManager::getModel("pBattleFloorTmp"), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pBattleFloorText"));

	Matrix world = Matrix(IDENTITY);
	pGObj_Plane->SetWorld(world);

	SubmitEntry();
	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 2.5f);
}

void BattleFloor::SceneEntry()
{
	SubmitUpdateRegistration();
	SubmitDrawRegistration();
}

BattleFloor::~BattleFloor()
{
	SubmitUpdateDeregistration();
	SubmitDrawDeregistration();
	delete pGObj_Plane;
}

void BattleFloor::Alarm0()
{
	DebugMsg::out("Alarm 0 Triggered\n");
	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM2, 2.5f);
}

void BattleFloor::Alarm2()
{
	DebugMsg::out("Alarm 2 Triggered\n");
	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 2.5f);
}


void BattleFloor::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_3D);
	pGObj_Plane->Render(pCam3D);
}

