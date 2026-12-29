//CollisionDispatchBase.h
//MM 2026

#ifndef _CollisionDispatchBase
#define _CollisionDispatchBase

//#include "Collidable.h"

class Collidable;
class CollisionDispatchBase
{
public:
	CollisionDispatchBase() = default;
	CollisionDispatchBase(const CollisionDispatchBase&) = delete; //none for now
	CollisionDispatchBase& operator=(const CollisionDispatchBase&) = delete;
	virtual ~CollisionDispatchBase() = default;

	virtual void ProcessCallbacks(Collidable* c1, Collidable* c2) = 0; //pure virt
};

#endif _CollisionDispatchBase

