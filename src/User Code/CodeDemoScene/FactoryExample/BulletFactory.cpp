// BulletPool
// MM 2025 - based on AB 2019

#include "BulletPool.h"
#include "Bullet.h"


BulletPool::BulletPool()
{

}

BulletPool::~BulletPool()
{
	//go through and delete
	while (!recycledItems.empty())
	{
		//ConsoleMsg::WriteLine("Deleting Bullet");
		if (recycledItems.top() != nullptr)
		{
			delete recycledItems.top();
			recycledItems.pop();
		}
	}
}

Bullet* BulletPool::getBullet()
{
	Bullet* b;

	if (recycledItems.empty())
	{
		//ConsoleMsg::WriteLine("Created new Bullet");

		b = new Bullet();
	}
	else
	{
		//ConsoleMsg::WriteLine("Recycled Bullet");

		b = recycledItems.top();
		recycledItems.pop();

		b->RegisterToCurrentScene();
	}

	return b;
}

void BulletPool::returnBullet(Bullet* b)
{
	recycledItems.push(b);
	//ConsoleMsg::WriteLine("Recycled Stack Size: " + Tools::ToString(recycledItems.size()));
}