//TestSprite.cpp
//MM 2026

#include "TestSprite.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"

TestSprite::TestSprite()
{
	testSprite = new TitanSprite();
	testSprite->setScaleFactor(1, 1);
	SubmitDrawRegistration();
}

TestSprite::~TestSprite()
{
	SubmitDrawDeregistration();
	delete testSprite;
}

void TestSprite::Draw2D()
{
	Camera* pCam2D = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_2D);
	testSprite->Render(pCam2D);
}
