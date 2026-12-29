//Collidable.cpp
//MM 2026

#include "Collidable.h"
#include "Commands/CollisionRegistrationCommand.h"
#include "Commands/CollisionDeregistrationCommand.h"
#include "CollisionManager.h"

#include "../Scene/SceneManager.h"
#include "../Scene/Scene.h"
#include "../Scene/SceneAttorney.h"
#include "CollisionVolume/CollisionVolumeBSphere.h"
#include "CollisionVolume/CollisionVolumeAABB.h"
#include "CollisionVolume/CollisionVolumeOBB.h"

/// <summary>
/// \ingroup Collidable Collision
/// (1) Creates the collision commands.<br>
/// (2) Sets the registration state to Deregistered.<br>
/// (3) Sets the group ID to Undefined.
/// </summary>
Collidable::Collidable()
	:pColVolume(nullptr)
{
	crCommand = new CollisionRegistrationCommand(this);
	cdCommand = new CollisionDeregistrationCommand(this);
	currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
	myID = CollisionManager::PWID_UNDEFINED;
}

/// <summary>
/// \ingroup Collidable Collision
/// (1) Deletes the collision commands.<br>
/// (2) If pColVolume is valid (has been set), deletes it.<br>
/// (3) Sets registration state back to Deregistered.
/// </summary>
Collidable::~Collidable()
{
	delete crCommand;
	delete cdCommand;
	if (pColVolume) delete pColVolume;
	currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
}

/// <summary>
/// \ingroup Collidable Collision
/// Set's the Collidable's collider model using the enum class VOLUME_TYPE.
/// </summary>
/// <param name="_mod"></param>
/// <param name="_v"></param>
void Collidable::setColliderModel(Model* _mod, VOLUME_TYPE _v)
{
	assert(_mod);
	pColModel = _mod;

	//in case of switch
	if (pColVolume) delete pColVolume;
	pColVolume = nullptr;

	switch (_v)
	{
	case VOLUME_TYPE::BSPHERE:
		pColVolume = new CollisionVolumeBSphere();
		break;
	case VOLUME_TYPE::AABB:
		pColVolume = new CollisionVolumeAABB();
		break;
	case VOLUME_TYPE::OBB:
		pColVolume = new CollisionVolumeOBB();
		break;
	default:
		assert("Unknown Volume Type");
		break;
	}
	defaultSphere.ComputeData(pColModel, Matrix(IDENTITY));
}

/// <summary>
/// \ingroup Collidable Collision
/// Accessed by user to update Collision Data.<br> Call this function every time a GameObject registered for collision updates its world matrix.<br> CollisionTutorial.
/// </summary>
void Collidable::UpdateCollisionData(const Matrix& _mat)
{
	pColVolume->ComputeData(pColModel, _mat);
	defaultSphere.ComputeData(pColModel, _mat);
}

/// <summary>
/// \ingroup Collidable Collision
/// Accessed by user to submit Collision Registration.
/// </summary>
void Collidable::SubmitCollisionRegistration()
{
	assert(currRegState == RegistrationState::CURRENTLY_DEREGISTERED);
	SceneAttorney::Collision::SubmitCommand(SceneManager::getCurrScene(), crCommand);
	currRegState = RegistrationState::PENDING_REGISTRATION;
}

/// <summary>
/// \ingroup Collidable Collision
/// Accessed by user to submit Collision Deregistration. See CollisionTutorial.
/// </summary>
void Collidable::SubmitCollisionDeregistration()
{
	assert(currRegState == RegistrationState::CURRENTLY_REGISTERED);
	SceneAttorney::Collision::SubmitCommand(SceneManager::getCurrScene(), cdCommand);
	currRegState = RegistrationState::PENDING_DEREGISTRATION;
}

/// <summary>
/// \ingroup Collidable Collision
/// Registers the GameObject as Collidable in the Scene. Accessed through attorney.
/// </summary>
void Collidable::SceneRegistration()
{
	assert(currRegState == RegistrationState::PENDING_REGISTRATION);
	//SceneAttorney::Collision::Register(SceneManager::getCurrScene(), this);
	SceneAttorney::Collision::getCollisionManager()->getColGroup(myID)->Register(this);
	currRegState = RegistrationState::CURRENTLY_REGISTERED;
}

/// <summary>
/// \ingroup Collidable Collision
/// Deregisters the GameObject as Collidable in the Scene. Accessed through attorney.
/// </summary>
void Collidable::SceneDeregistration()
{
	assert(currRegState == RegistrationState::PENDING_DEREGISTRATION);
	//SceneAttorney::Collision::Deregister(SceneManager::getCurrScene(), this);
	SceneAttorney::Collision::getCollisionManager()->getColGroup(myID)->Deregister(this);
	currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
}
