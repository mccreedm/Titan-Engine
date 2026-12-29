#include "GrassTerrain.h"
#include "../../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"
#include "../../../TitanEngine Files/Collision/Visualizer/Visualizer.h"

GrassTerrain::GrassTerrain()
	:Terrain("pGrassText")
{
}

void GrassTerrain::Initialize()
{
	setColliderModel(pGObj_Floor->getModel(), VOLUME_TYPE::BSPHERE);
	SetCollidableGroup<GrassTerrain>();
	SubmitCollisionRegistration();
	SetPos(Matrix(TRANS, 0, 0, 0));
}

GrassTerrain::~GrassTerrain()
{
	SubmitExit();
	delete pGObj_Floor;
}

void GrassTerrain::SceneExit()
{
	SubmitCollisionDeregistration();
	SubmitDrawDeregistration();
}

void GrassTerrain::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Floor->Render(pCam3D);
	//Visualizer::ShowCollisionVolume(getCollVolume(), Colors::Green);
}

void GrassTerrain::Collision(Tank*)
{
	//nothing here...
}
