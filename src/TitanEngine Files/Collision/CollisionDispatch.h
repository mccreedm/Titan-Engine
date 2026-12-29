//CollisionDispatch.h
//MM 2026

#ifndef _CollisionDispatch
#define _CollisionDispatch

#include "CollisionDispatchBase.h"
//#include "Collidable.h"

template <typename C1, typename C2>
class CollisionDispatch : public CollisionDispatchBase
{
public:
	CollisionDispatch() = default;
	CollisionDispatch(const CollisionDispatch&) = delete; //none for now
	CollisionDispatch& operator=(const CollisionDispatch&) = delete;
	~CollisionDispatch() = default;

	/// <summary>
	/// Simply calls both Collidables' Collision functions.<br> Fails if one is unimplemented.
	/// </summary>
	/// <param name="c1"></param>
	/// <param name="c2"></param>
	virtual void ProcessCallbacks(Collidable* c1, Collidable* c2)
	{
		C1* pDerCol1 = static_cast<C1*>(c1);
		C2* pDerCol2 = static_cast<C2*>(c2);

		pDerCol1->Collision(pDerCol2);
		pDerCol2->Collision(pDerCol1);
	}
};

#endif _CollisionDispatch

