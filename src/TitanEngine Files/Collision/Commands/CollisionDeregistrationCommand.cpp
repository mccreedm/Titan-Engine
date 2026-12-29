//CDC.cpp
//MM 2026
#include "CollisionDeregistrationCommand.h"
#include "../CollidableAttorney.h"

/// <summary>
/// \ingroup CollisionDeregistrationCommand Collision
/// Simply sets pCol to the provided Collidable.
/// </summary>
/// <param name="_c"></param>
CollisionDeregistrationCommand::CollisionDeregistrationCommand(Collidable* _c)
	:pCol(_c)
{
}

/// <summary>
/// \ingroup CollisionDeregistrationCommand Collision
/// Requests CollidableAttorney to deregister the Collidable from the scene.
/// </summary>
void CollisionDeregistrationCommand::Execute()
{
	CollidableAttorney::Registration::SceneDeregistration(pCol);
}