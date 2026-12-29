//SwapScene.cpp
//MM 2026

#include "SwapScene.h"

//inanimate
#include "Cube.h"

//animate
#include "Tank.h"
#include "UFO.h"

#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Titan.h"

void SwapScene::Initialize()
{
	pTank = new Tank();

	pC1 = new Cube();
	pC1->setScale(20.0f, 30.0f, 20.0f);
	pC1->setPos(35.0f, 35.0f, 10.0f);

	pC2 = new Cube();
	pC2->setScale(20.0f, 10.0f, 10.0f);
	pC2->setPos(-20.0f, 30.0f, 50.0f);

	pC3 = new Cube();
	pC3->setScale(5.0f, 10.0f, 5.0f);
	pC3->setPos(-25.0f, 10.0f, 25.0f);

	pUFO = new UFO();

	//pTank->UpdateCamera(cManager->getCurrCam());

	SetCollisionPair<Tank, Cube>();
	SetCollisionSelf<Cube>();

}

void SwapScene::SceneEnd()
{
	delete pTank;
	delete pUFO;
	delete pC1;
	delete pC2;
	delete pC3;
}