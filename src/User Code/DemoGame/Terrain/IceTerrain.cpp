#include "IceTerrain.h"
#include "../../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"
#include "../../../TitanEngine Files/Collision/Visualizer/Visualizer.h"

IceTerrain::IceTerrain()
	:Terrain("pIceText")
{
}

void IceTerrain::Initialize()
{
	setColliderModel(pGObj_Floor->getModel(), VOLUME_TYPE::BSPHERE);
	SetCollidableGroup<IceTerrain>();
	SubmitCollisionRegistration();
}

IceTerrain::~IceTerrain()
{
	SubmitExit();
	delete pGObj_Floor;
}

void IceTerrain::SceneExit()
{
	SubmitCollisionDeregistration();
	SubmitDrawDeregistration();
}

void IceTerrain::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Floor->Render(pCam3D);
	//Visualizer::ShowCollisionVolume(getCollVolume(), Colors::Blue);
}

void IceTerrain::Collision(Tank*)
{
	//nothing here...
}
