// BulletPool
// MM 2025 - based on AB 2019

#ifndef _BulletPool
#define _BulletPool

#include <stack>
#include <vector>
#include "Matrix.h"
#include "Bullet.h"

class HUD;
class Bullet;
class BulletPool
{
private:
	std::stack<Bullet*> recycledItems;
	std::vector<Bullet*> allBullets;
	HUD* pHud;
	Bullet::BULLET_TYPE currType = Bullet::BULLET_TYPE::NORMAL;
public:
	BulletPool();
	BulletPool(const BulletPool&) = delete;
	BulletPool& operator=(const BulletPool&) = delete;
	~BulletPool();

	Bullet* getBullet(const Matrix& _tankLoc);
	void returnBullet(Bullet* b);
	void setHUDPtr(HUD* _h) { pHud = _h; }
	void setType(Bullet::BULLET_TYPE t);

};


#endif _BulletPool


