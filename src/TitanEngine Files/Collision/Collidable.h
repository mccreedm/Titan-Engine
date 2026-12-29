//Collidable.h
//MM 2026

#ifndef _Collidable
#define _Collidable

#include <stdlib.h>
#include "../Scene/SceneAttorney.h"
#include "../GameObject/RegistrationState.h"
#include "Model.h"
#include "CollisionVolume/CollisionVolume.h"
#include "CollisionVolume/CollisionVolumeBSphere.h"

class CollisionManager;
class CollidableGroup;
class CollisionRegistrationCommand;
class CollisionDeregistrationCommand;
class Collidable
{
private:
	friend class CollidableAttorney;
	CollisionManager::PWTypeID myID;
 
	RegistrationState currRegState;
	CollisionRegistrationCommand* crCommand;
	CollisionDeregistrationCommand* cdCommand;

	void SceneRegistration();
	void SceneDeregistration();
	void setStorageLR(CollidableGroup::StorageListRef _lr) { pMyDeleteRef = _lr; }

	CollidableGroup::StorageListRef pMyDeleteRef;
	Model* pColModel;
	CollisionVolume* pColVolume;
	CollisionVolumeBSphere defaultSphere;

protected:
	template <typename C>
	void SetCollidableGroup()
	{
		myID = SceneAttorney::Collision::getCollisionManager()->GetTypeID<C>();
	}
	void SubmitCollisionRegistration();
	void SubmitCollisionDeregistration();
public:
	Collidable();
	Collidable(const Collidable&) = delete; //none for now
	Collidable& operator=(const Collidable&) = delete;
	virtual ~Collidable();

	enum VOLUME_TYPE
	{
		BSPHERE,
		AABB,
		OBB
	};

	CollidableGroup::StorageListRef getStorageLR() { return pMyDeleteRef; }
	const CollisionVolume& getCollVolume() { return *pColVolume; }
	const CollisionVolumeBSphere& getBSphere() { return defaultSphere; }
	void setColliderModel(Model* _mod, VOLUME_TYPE _v);
	void UpdateCollisionData(const Matrix& _mat);
	virtual void CollisionTerrain() {};
};

#endif _Collidable
