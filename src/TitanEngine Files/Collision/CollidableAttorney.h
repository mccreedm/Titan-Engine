//CollidableAttorney
//MM 2026

#ifndef _CollidableAttorney
#define _CollidableAttorney

#include "Collidable.h"

//class Collidable;
class CollidableAttorney
{
public:
	class Registration
	{
		friend class CollisionRegistrationCommand;
		friend class CollisionDeregistrationCommand;
		friend class CollidableGroup;
	private:
		static void SceneRegistration(Collidable* _c) { _c->SceneRegistration(); }
		static void SceneDeregistration(Collidable* _c) { _c->SceneDeregistration(); }
		static void SetStorageLR(CollidableGroup::StorageListRef _lr, Collidable* _c) { _c->setStorageLR(_lr); }
	};
};

#endif _CollidableAttorney
