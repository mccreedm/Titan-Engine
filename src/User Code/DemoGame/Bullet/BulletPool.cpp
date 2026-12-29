//BulletPool.cpp
//MM 2026
#include "BulletPool.h"
#include "Bullet.h"

BulletPool::BulletPool()
{
}

/// <summary>
/// NEW: all bullets are stored and we delete from there so active bullets are deleted too
/// </summary>
BulletPool::~BulletPool()
{
	for (Bullet* b : allBullets)
	{
		if (b != nullptr)
		{
			//b->SceneExit();
			delete b;
		}
	}
	allBullets.clear();
	while (!recycledItems.empty()) recycledItems.pop();
	//while (!recycledItems.empty())
	//{
	//	if (recycledItems.top() != nullptr)
	//	{
	//		delete recycledItems.top();
	//		recycledItems.pop();
	//	}
	//}
}

Bullet* BulletPool::getBullet(const Matrix& _tankLoc)
{
	Bullet* b;

	if (recycledItems.empty())
	{
		b = new Bullet();
		allBullets.push_back(b);
	}
	else
	{

		b = recycledItems.top();
		recycledItems.pop();

	}
	b->Initialize(_tankLoc);
	b->SetPool(this);
	b->setHUDPtr(pHud);
	b->changeType(currType);
	return b;
}

void BulletPool::returnBullet(Bullet* b)
{
	b->SceneExit();
	recycledItems.push(b);
}

void BulletPool::setType(Bullet::BULLET_TYPE t)
{
	currType = t;
}
