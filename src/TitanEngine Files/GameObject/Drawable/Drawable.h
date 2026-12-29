//Drawable.h
//MM 2026

#ifndef _Drawable
#define _Drawable

#include "../RegistrationState.h"
#include "DrawableManager.h"

class Camera;
class DrawRegistrationCommand;
class DrawDeregistrationCommand;
class Drawable
{
public:
	Drawable();
	Drawable(const Drawable&) = delete; //none for now
	Drawable& operator=(const Drawable&) = delete;
	virtual ~Drawable();

	void SubmitDrawRegistration();
	void SubmitDrawDeregistration();
	DrawableManager::StorageListRef getStorageLR() { return pMyDeleteRef; }

private:
	friend class DrawableAttorney;
	virtual void Draw() {};
	virtual void Draw2D() {};
	virtual void SceneRegistration();
	virtual void SceneDeregistration();
	void setStorageLR(DrawableManager::StorageListRef _lr) { pMyDeleteRef = _lr; }

	DrawableManager::StorageListRef pMyDeleteRef;

	DrawRegistrationCommand* drCommand;
	DrawDeregistrationCommand* ddCommand;
	RegistrationState currRegState;
};
#endif _Drawable