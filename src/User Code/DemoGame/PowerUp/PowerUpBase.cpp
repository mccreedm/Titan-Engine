#include "PowerUpBase.h"
#include "../../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"

PowerUpBase::PowerUpBase()
{
	//pGObj_PowerUp = new GraphicsObject_TextureFlat(ModelManager::getModel("pBulletTmp"), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pBasePowerUpText"));
	//SubmitDrawRegistration();
}

PowerUpBase::~PowerUpBase()
{
	//SubmitDrawDeregistration();
	//delete pGObj_PowerUp;
}

void PowerUpBase::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_PowerUp->Render(pCam3D);
}

void PowerUpBase::SetPos(const Matrix& _pos)
{
	PURotTrans = Matrix(ROT_Y, 0) * _pos;
	Matrix world = PowerUpScale * PURotTrans;
	pGObj_PowerUp->SetWorld(world);
	UpdateCollisionData(pGObj_PowerUp->getWorld());
}
