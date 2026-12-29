//DrawableAttorney
//MM 2026

#ifndef _DrawableAttorney
#define _DrawableAttorney

#include "Drawable.h"

class DrawableAttorney
{
public:
	class GameLoop
	{
	private:
		friend class DrawableManager;
		static void Draw(Drawable* _d) { _d->Draw(); }
		static void Draw2D(Drawable* _d) { _d->Draw2D(); }
		static void SetStorageLR(DrawableManager::StorageListRef _lr, Drawable* _d) { _d->setStorageLR(_lr); }
	};

public:
	class Registration
	{
		friend class DrawRegistrationCommand;
		friend class DrawDeregistrationCommand;
	private:
		static void SceneRegistration(Drawable* _d) { _d->SceneRegistration(); }
		static void SceneDeregistration(Drawable* _d) { _d->SceneDeregistration(); }

	};
};

#endif _DrawableAttorney
