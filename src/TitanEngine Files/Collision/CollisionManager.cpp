//CollisionManager.cpp
//MM 2026

#include "CollisionManager.h"
#include "../Math/PWMathTools.h"
#include "Collidable.h"
#include "CollisionVolume/CollisionVolumeBSphere.h"

CollisionManager::PWTypeID CollisionManager::TypeIDNextNumber = 0;

/// <summary>
/// \ingroup CollisionManager Collision
/// Limit 32 for now.
/// </summary>
CollisionManager::CollisionManager()
{
	colGroupCollection.resize(MAX_COLLISION_GROUP, nullptr);
}

/// <summary>
/// \ingroup CollisionManager Collision
/// Deletes all of both collections.<br>
/// Clears the test commands collection for safety.
/// </summary>
CollisionManager::~CollisionManager()
{
	for (auto group : colGroupCollection)
	{
		delete group;
	}
	colGroupCollection.clear();
	for (auto cmd : colTestCommands)
	{
		delete cmd;
	}
	colTestCommands.clear();
}

/// <summary>
/// \ingroup CollisionManager Collision
/// Returns the collision group that corresponds with the given ID.
/// </summary>
/// <param name="_id"></param>
/// <returns></returns>
CollidableGroup* CollisionManager::getColGroup(PWTypeID _id)
{
	return colGroupCollection[_id];
}

/// <summary>
/// \ingroup CollisionManager Collision
/// Updates each of the AABBs (one per frame), then iterates through all Collision Test commands and executes them.
/// </summary>
void CollisionManager::ProcessCollisions()
{
	//since this is once per frame, safe place to do this
	for (auto& g : colGroupCollection)
	{
		if (g) g->UpdateAABB();
	}

	for (CollisionTestCommands::iterator it = colTestCommands.begin(); it != colTestCommands.end(); it++)
	{
		(*it)->Execute();
	}
}

/// <summary>
/// \ingroup CollisionManager Collision
/// Called by proxy to set collidable group.
/// </summary>
void CollisionManager::setGroupForTypeID(CollisionManager::PWTypeID _p)
{
	if (colGroupCollection[_p] == nullptr) colGroupCollection[_p] = new CollidableGroup(); //if the group with this type id doesnt exist, make one 
}



