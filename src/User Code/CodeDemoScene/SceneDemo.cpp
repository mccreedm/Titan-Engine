//SceneDemo.cpp
//MM 2026

#include "SceneDemo.h"
#include "WorldPlane.h"
#include "Frigate.h"
#include "House.h"
#include "Enemy.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"

void SceneDemo::Initialize()
{
	pPlane = new WorldPlane();
	pHouse = new House();
	pE1 = new Enemy();
	pE2 = new Enemy();
	pE1->setPos(0.0f, 10.0f, -20.0f);
	pE2->setPos(0.0f, 20.0f, 20.0f);
	//pTank->UpdateCamera(cManager->getCurrCam());

	SetCollisionPair<House, Enemy>();
	SetCollisionSelf<Enemy>();
}

void SceneDemo::SceneEnd()
{
	delete pPlane;
	delete pHouse;
	delete pE1;
	delete pE2;
}