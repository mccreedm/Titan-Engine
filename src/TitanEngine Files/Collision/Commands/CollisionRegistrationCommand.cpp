//CRC.cpp
//MM 2026
#include "CollisionRegistrationCommand.h"
#include "../CollidableAttorney.h"


/// <summary>
/// \ingroup CollisionRegistrationCommand Collision
/// Simply sets pCol to the provided Collidable.
/// </summary>
/// <param name="_c"></param>
CollisionRegistrationCommand::CollisionRegistrationCommand(Collidable* _c)
	:pCol(_c)
{
}

/// <summary>
/// \ingroup CollisionRegistrationCommand Collision
/// Requests CollidableAttorney to register the Collidable to the scene.
/// </summary>
void CollisionRegistrationCommand::Execute()
{
	CollidableAttorney::Registration::SceneRegistration(pCol);
}