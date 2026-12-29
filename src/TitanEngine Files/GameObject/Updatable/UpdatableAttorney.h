//UpdatableAttorney
//MM 2026

#ifndef _UpdatableAttorney
#define _UpdatableAttorney

#include "Updatable.h"

class UpdatableAttorney
{
public:
	class GameLoop
	{
	private:
		friend class UpdatableManager;
		static void Update(Updatable* _u) { _u->Update(); }
		static void SetStorageLR(UpdatableManager::StorageListRef _lr, Updatable* _u) { _u->setStorageLR(_lr); }
	};

public:
	class Registration
	{
		friend class UpdateRegistrationCommand;
		friend class UpdateDeregistrationCommand;
	private:
		static void SceneRegistration(Updatable* _u) { _u->SceneRegistration(); }
		static void SceneDeregistration(Updatable* _u) { _u->SceneDeregistration(); }

	};
};

#endif _DrawableAttorney
