#include "Terrain.h"
#include "../../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"

Terrain::Terrain(const std::string& pText)
{
	TerrainScale.set(SCALE, 1.0f, 1.0f, 1.0f);
	pGObj_Floor = new GraphicsObject_TextureFlat(ModelManager::getModel("pBattleFloorTmp"), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture(pText));
	Matrix world = Matrix(IDENTITY);
	pGObj_Floor->SetWorld(world);
	SubmitDrawRegistration();
}

Terrain::~Terrain()
{
	//delete pGObj_Floor;
}

void Terrain::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Floor->Render(pCam3D);
}

void Terrain::SetPos(const Matrix& _pos)
{
	TerrainRotTrans = Matrix(ROT_Y, 0) * _pos;
	Matrix world = TerrainScale * TerrainRotTrans;
	pGObj_Floor->SetWorld(world);
	UpdateCollisionData(pGObj_Floor->getWorld());
}
