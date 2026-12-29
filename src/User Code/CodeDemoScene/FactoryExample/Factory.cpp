// SceneManager
// mm 2026

#include "Factory.h"
#include "Bullet.h"

Factory* Factory::ptrInstance = nullptr; //important for singletons, initialize to nullptr

Factory::Factory()
	:myBullet(nullptr)
{
}

//Bullet* Factory::privCreateBullet()
//{
//	
//}
//
//void Factory::privReturnBullet(Bullet* _b)
//{
//	
//}

void Factory::Delete()
{
	if (ptrInstance != nullptr)
	{
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}
