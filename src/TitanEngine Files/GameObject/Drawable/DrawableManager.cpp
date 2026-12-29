//DrawableManager.cpp
//MM 2026

#include "DrawableManager.h"
#include "DrawableAttorney.h"

/// <summary>
/// \ingroup GameObjectDerivatives
///	Fast registration using storageList reference
/// </summary>
void DrawableManager::Register(Drawable* _u)
{
	//_u->setStorageLR(drawList.insert(drawList.end(), _u));
	DrawableAttorney::GameLoop::SetStorageLR(drawList.insert(drawList.end(), _u), _u);
}

/// <summary>
/// \ingroup GameObjectDerivatives
///	Fast deregistration using storageList reference
/// </summary>
void DrawableManager::Deregister(Drawable* _u)
{
	drawList.erase(_u->getStorageLR());
}

/// <summary>
/// \ingroup GameObjectDerivatives
///	ONLY does the 3D elements - so we can call 2D LAST to render on top of the 3D
/// </summary>
void DrawableManager::ProcessElements()
{
	for (Drawable* u : drawList)
	{
		DrawableAttorney::GameLoop::Draw(u);
	}
	Process2DElements(); //2D AFTER 3D ON PURPOSE
}

/// <summary>
/// \ingroup GameObjectDerivatives
///	ONLY does the 2D elements - so we can call 2D LAST to render on top of the 3D
/// </summary>
void DrawableManager::Process2DElements()
{
	for (Drawable* u : drawList)
	{
		DrawableAttorney::GameLoop::Draw2D(u);
	}
}
