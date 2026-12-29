//Crusher.cpp
//MM 2026

#include "Crusher.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

#include "../../TitanEngine Files/Collision/Visualizer/Visualizer.h"
#include "../../TitanEngine Files/Collision/Visualizer/Colors.h"

Crusher::Crusher()
{
	pGObj_Crusher = new GraphicsObject_TextureFlat(ModelManager::getDefCube(), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pCubeText"));

	setScale(15.0f, 15.0f, 15.0f);
	CrusherRotTrans = Matrix(ROT_Z, -90) * Matrix(TRANS, xLoc, yLoc, zLoc);
	Matrix tmp = CrusherScale * CrusherRotTrans;
	pGObj_Crusher->SetWorld(tmp);

	SubmitEntry();
}

void Crusher::SceneEntry()
{
	SubmitUpdateRegistration();
	SubmitDrawRegistration();

	SetCollidableGroup<Crusher>();
	SubmitCollisionRegistration();
	setColliderModel(pGObj_Crusher->getModel(), VOLUME_TYPE::BSPHERE);
	UpdateCollisionData(pGObj_Crusher->getWorld());
}

void Crusher::setScale(float _xFactor, float _yFactor, float _zFactor)
{
	CrusherScale.set(SCALE, _xFactor, _yFactor, _zFactor);
	Matrix tmp = CrusherScale * CrusherRotTrans;
	pGObj_Crusher->SetWorld(tmp);
}

void Crusher::setPos(float _xFactor, float _yFactor, float _zFactor)
{
	xLoc = _xFactor;
	zLoc = _zFactor;
	yLoc = _yFactor;

	CrusherRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, xLoc, yLoc, zLoc);
	Matrix tmp = CrusherScale * CrusherRotTrans;

	pGObj_Crusher->SetWorld(tmp);
	//UpdateCollisionData(pGObj_Crusher->getWorld());
}

void Crusher::SceneExit()
{
	SubmitUpdateDeregistration();
	SubmitDrawDeregistration();
	SubmitCollisionDeregistration();
}

Crusher::~Crusher()
{
	//SubmitExit();
	delete pGObj_Crusher;
}

void Crusher::Collision(Tank*)
{
}

void Crusher::Collision(Bullet*)
{
	health -= 1;
	if (health == 0) SubmitExit();
}

void Crusher::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Crusher->Render(pCam3D);
	//Visualizer::showBSphere(getBSphere(), Colors::Red);
}

void Crusher::Update()
{
	if (std::abs(yLoc) >= 20.0f) yMove *= -1;
	yLoc -= yMove;
	Matrix transTmp = Matrix(TRANS, xLoc, yLoc, zLoc);
	Matrix world = CrusherScale * transTmp;
	pGObj_Crusher->SetWorld(world);
	UpdateCollisionData(pGObj_Crusher->getWorld());
}

