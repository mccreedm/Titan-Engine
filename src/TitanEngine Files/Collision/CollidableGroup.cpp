//CollidableGroup.cpp
//MM 2026

#include "CollidableGroup.h"
#include "Collidable.h"
#include "CollidableAttorney.h"
#include "CollisionVolume/CollisionVolumeAABB.h"

/// <summary>
/// \ingroup CollidableGroup Collision
/// Registers the provided Collidable to the group through the CollidableAttorney, setting a StorageListRef to the end.
/// </summary>
/// <param name="_c"></param>
void CollidableGroup::Register(Collidable* _c)
{
	CollidableAttorney::Registration::SetStorageLR(CollideCol.insert(CollideCol.end(), _c), _c);
	//CollideCol.push_back(_c);
}

/// <summary>
/// \ingroup CollidableGroup Collision
/// Deregisters the provided Collidable from the group using the StorageListRef stored within the Collidable.
/// </summary>
/// <param name="_c"></param>
void CollidableGroup::Deregister(Collidable* _c)
{
	CollideCol.erase(_c->getStorageLR());
	//auto it = std::find(CollideCol.begin(), CollideCol.end(), _c); //find it
	//assert(it != CollideCol.end()); //make sure we're not at the end or it'll explode
	//CollideCol.erase(it);
}


/// <summary>
/// \ingroup CollidableGroup Collision
/// Updates the group's AABB by doing the following:<br>
/// (1) Checking to make sure the Collidable Collection has content.<br>
/// (2) Beginning with the first Collidable, getting the default BSphere and calculating the min/max and radii vector using its center/radius.<br>
/// (3) Comparing to the first Collidable's data, iterates through the rest of the CollidableCol and compares the data.<br>
/// (4) Sets the min/max of the AABB at the end, thereby updating it.<br>
/// </summary>
void CollidableGroup::UpdateAABB()
{
	if (CollideCol.empty()) return;

	auto it = CollideCol.begin();

	//bMin = center - radius
	//bMax = center + radius
	const CollisionVolumeBSphere& pBSphere = (*it)->getBSphere();
	float radius = pBSphere.getRadius();
	Vect center = pBSphere.getCenter();

	Vect rVect = Vect(radius, radius, radius);
	Vect bMin = center - rVect;
	Vect bMax = center + rVect;

	it++;

	//no first condition needed
	for (; it != CollideCol.end(); it++)
	{
		const CollisionVolumeBSphere& pBSphere2 = (*it)->getBSphere();
		float radius2 = pBSphere2.getRadius();
		Vect center2 = pBSphere2.getCenter();

		Vect rVect2 = Vect(radius2, radius2, radius2);
		Vect tmpMin = center2 - rVect2;
		Vect tmpMax = center2 + rVect2;

		float minX = std::min(bMin.X(), tmpMin.X());
		float minY = std::min(bMin.Y(), tmpMin.Y());
		float minZ = std::min(bMin.Z(), tmpMin.Z());

		float maxX = std::max(bMax.X(), tmpMax.X());
		float maxY = std::max(bMax.Y(), tmpMax.Y());
		float maxZ = std::max(bMax.Z(), tmpMax.Z());

		bMin = Vect(minX, minY, minZ);
		bMax = Vect(maxX, maxY, maxZ);

	}

	groupAABB.setMinMax(bMin, bMax);
}
