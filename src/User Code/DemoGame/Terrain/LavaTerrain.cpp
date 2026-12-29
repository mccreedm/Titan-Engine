#include "LavaTerrain.h"
#include "../../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"
#include "../../../TitanEngine Files/Collision/Visualizer/Visualizer.h"

LavaTerrain::LavaTerrain()
	:Terrain("pFirePowerUpText")
{
	//pGObj_Floor = new GraphicsObject_TextureFlat(ModelManager::getModel("pBattleFloorTmp"), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pFirePowerUpText"));
}

void LavaTerrain::Initialize()
{
	SetCollidableGroup<LavaTerrain>();
	SubmitCollisionRegistration();
	setColliderModel(pGObj_Floor->getModel(), VOLUME_TYPE::AABB);
}

LavaTerrain::~LavaTerrain()
{
	SubmitExit();
	delete pGObj_Floor;
}

void LavaTerrain::SceneExit()
{
	SubmitCollisionDeregistration();
	SubmitDrawDeregistration();
}

void LavaTerrain::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Floor->Render(pCam3D);
	Visualizer::ShowCollisionVolume(getCollVolume(), Colors::Red);
}

void LavaTerrain::Collision(Tank*)
{
	//nothing here...
}
