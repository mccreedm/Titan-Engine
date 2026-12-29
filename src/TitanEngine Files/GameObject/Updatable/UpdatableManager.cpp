//UpdatableManager.cpp
//MM 2026

#include "UpdatableManager.h"
#include "Updatable.h"
#include "UpdatableAttorney.h"

/// <summary>
/// \ingroup GameObjectDerivatives
///	Fast registration using storageList reference
/// </summary>
void UpdatableManager::Register(Updatable* _u)
{
	//_u->setStorageLR(updateList.insert(updateList.end(), _u));
	UpdatableAttorney::GameLoop::SetStorageLR(updateList.insert(updateList.end(), _u), _u);
}

/// <summary>
/// \ingroup GameObjectDerivatives
///	Fast deregistration using storageList reference
/// </summary>
void UpdatableManager::Deregister(Updatable* _u)
{
	updateList.erase(_u->getStorageLR());
}

void UpdatableManager::ProcessElements()
{
	for (Updatable* u : updateList)
	{
		UpdatableAttorney::GameLoop::Update(u);
		//u->Update();
	}
}