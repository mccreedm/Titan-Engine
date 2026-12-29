#include "ElectricPowerUp.h"
#include "../../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../../TitanEngine Files/Scene/SceneManager.h"
#include "../../../TitanEngine Files/Scene/Scene.h"

ElectricPowerUp::ElectricPowerUp()
{
	pGObj_PowerUp = new GraphicsObject_TextureFlat(ModelManager::getModel("pBulletTmp"), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pElectricPowerUpText"));
}

void ElectricPowerUp::Initialize()
{
	PowerUpScale.set(SCALE, 2.0f, 2.0f, 2.0f);
	PURotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, -30.0f, 5.0f, 0);
	Matrix tmp = PowerUpScale * PURotTrans;
	pGObj_PowerUp->SetWorld(tmp);
	SubmitDrawRegistration();
	SetCollidableGroup<ElectricPowerUp>();
	SubmitCollisionRegistration();
	setColliderModel(pGObj_PowerUp->getModel(), VOLUME_TYPE::BSPHERE);
	UpdateCollisionData(tmp);
}

void ElectricPowerUp::SceneExit()
{
	SubmitDrawDeregistration();
	SubmitCollisionDeregistration();
}

ElectricPowerUp::~ElectricPowerUp()
{
	SubmitExit();
	delete pGObj_PowerUp;
}

void ElectricPowerUp::Collision(Tank*)
{
	SceneExit();
}

void ElectricPowerUp::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_PowerUp->Render(pCam3D);
}

