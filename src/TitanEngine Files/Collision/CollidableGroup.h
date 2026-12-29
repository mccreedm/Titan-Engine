//CollidableGroup.h
//MM 2026

#ifndef _CollidableGroup
#define _CollidableGroup

#include <list>
#include "CollisionVolume/CollisionVolumeAABB.h"

class Collidable;
class CollidableGroup : public Align16
{
public:
	CollidableGroup() = default;
	CollidableGroup(const CollidableGroup&) = delete; //none for now
	CollidableGroup& operator=(const CollidableGroup&) = delete;
	~CollidableGroup() = default;

	using CollidableCollection = std::list<Collidable*>;
	const CollidableCollection& getColliderCollection() { return CollideCol; }
	void Register(Collidable* _c);
	void Deregister(Collidable* _c);
	void UpdateAABB();
	const CollisionVolumeAABB& getAABB() const { return groupAABB; }
private:
	CollidableCollection CollideCol;
	CollisionVolumeAABB groupAABB;
public:
	using StorageListRef = CollidableCollection::iterator;
};

#endif _CollidableGroup
