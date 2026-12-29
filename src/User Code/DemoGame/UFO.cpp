//UFO.cpp
//MM 2026

#include "UFO.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

UFO::UFO()
{
	pGObj_UFO = new GraphicsObject_TextureLight(ModelManager::getModel("pUFOTmp"), ShaderManager::getShaderObj("pShaderObject_textureLight"), TextureManager::getTexture("pUFOText"), LightColor, LightPos);

	UFOScale.set(SCALE, 5.0f, 5.0f, 1.0f);
	UFORotTrans = Matrix(ROT_X, 90) * Matrix(TRANS, 0, 30.0f, 15.0f);
	Matrix tmp = UFOScale * UFORotTrans;
	pGObj_UFO->SetWorld(tmp);

	SubmitEntry();
}

void UFO::SceneEntry()
{
	SubmitDrawRegistration();
	SubmitUpdateRegistration();
	SetCollidableGroup<UFO>();
	SubmitCollisionRegistration();
}

void UFO::SceneExit()
{
	SubmitDrawDeregistration();
	SubmitUpdateDeregistration();
	SubmitCollisionDeregistration();
}

UFO::~UFO()
{
	SubmitExit();
	delete pGObj_UFO;
}

void UFO::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_UFO->Render(pCam3D);
}

void UFO::Update()
{
	rotTmp += inc;
	Matrix tiltTmp = Matrix(ROT_X, 190);
	Matrix orbitTmp = Matrix(ROT_Y, rotTmp);

	Matrix transTmp = Matrix(TRANS, rotRadius, 30.0f, 0.0f);
	Matrix world = UFOScale * tiltTmp * transTmp * orbitTmp;
	pGObj_UFO->SetWorld(world);
}

void UFO::setScale(float _xFactor, float _yFactor, float _zFactor)
{
	UFOScale.set(SCALE, _xFactor, _yFactor, _zFactor);
	Matrix tmp = UFOScale * UFORotTrans;
	pGObj_UFO->SetWorld(tmp);
}

void UFO::setPos(float _xFactor, float _yFactor, float _zFactor)
{
	UFORotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, _xFactor, _yFactor, _zFactor);
	Matrix tmp = UFOScale * UFORotTrans;
	pGObj_UFO->SetWorld(tmp);
}

