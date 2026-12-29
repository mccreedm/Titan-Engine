//SceneSwitch.cpp
//MM 2026

#include "SceneSwitch.h"
#include "WorldPlane.h"
#include "Frigate.h"
#include "House.h"
#include "Enemy.h"

void SceneSwitch::Initialize()
{
	pHouse = new House();
	pE1 = new Enemy();
	pE2 = new Enemy();

	SetCollisionPair<House, Enemy>();
}

void SceneSwitch::SceneEnd()
{
	delete pHouse;
	delete pE1;
	delete pE2;
}