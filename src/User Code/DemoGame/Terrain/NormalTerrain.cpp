#include "NormalTerrain.h"
#include "../../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"
#include "../../../TitanEngine Files/Collision/Visualizer/Visualizer.h"

NormalTerrain::NormalTerrain()
	:Terrain("pBattleFloorText")
{
}

void NormalTerrain::Initialize()
{
	SetCollidableGroup<NormalTerrain>();
	SubmitCollisionRegistration();
	setColliderModel(pGObj_Floor->getModel(), VOLUME_TYPE::BSPHERE);
	SetPos(Matrix(TRANS, 0, 0, 0));
}

NormalTerrain::~NormalTerrain()
{
	SubmitExit();
	delete pGObj_Floor;
}

void NormalTerrain::SceneExit()
{
	SubmitCollisionDeregistration();
	SubmitDrawDeregistration();
}

void NormalTerrain::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Floor->Render(pCam3D);
	//Visualizer::ShowCollisionVolume(getCollVolume(), Colors::Black);
}

void NormalTerrain::Collision(Tank*)
{
	//nothing here...
}
