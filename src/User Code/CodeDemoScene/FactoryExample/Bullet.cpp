// Bullet
// Andre Berthiaume, Aug 2012

#include "Bullet.h"
#include "BulletFactory.h"

//includes
#include "../../TitanEngine Files/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Textures/TextureManager.h"
#include "../../TitanEngine Files/Model/ModelManager.h"
#include "../../TitanEngine Files/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

Bullet::Bullet()
{
	pGObj_Bullet = new GraphicsObject_TextureLight(ModelManager::getModel("pBulletTmp"), ShaderManager::getShaderObj("pShaderObject_textureLight"), TextureManager::getTexture("pBulletText"), LightColor, LightPos);
	SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 2.5f);
}

void Bullet::Initialize()
{
	ShipScale.set(SCALE, 1.0f, 1.0f, 1.0f);
	ShipRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, 20, 0);
	Matrix tmp = ShipScale * ShipRotTrans;
	pGObj_Bullet->SetWorld(tmp);
}

void Bullet::Update()
{

}

void Bullet::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCurrCam();
	pGObj_Bullet->Render(pCam3D);
}

void Bullet::Destroy()
{
}