//InputableAttorney
//MM 2026

#ifndef _InputableAttorney
#define _InputableAttorney

#include "Inputable.h"

class InputableAttorney
{
public:
	class GameLoop
	{
	private:
		friend class SingleKeyEventManager;
		static void KeyPressed(Inputable* _i, AZUL_KEY _k) { _i->KeyPressed(_k); }
		static void KeyReleased(Inputable* _i, AZUL_KEY _k) { _i->KeyReleased(_k); }
		static void KeyUp(Inputable* _i, AZUL_KEY _k) { _i->KeyUp(_k); }
		static void KeyDown(Inputable* _i, AZUL_KEY _k) { _i->KeyDown(_k); }
		static void SetStorageLR(SingleKeyEventManager::StorageListRef _lr, Inputable* _i) { _i->setStorageLR(_lr); }
	};

public:
	class Registration
	{
		friend class InputRegistrationCommand;
		friend class InputDeregistrationCommand;
	private:
		static void KeyRegistration(Inputable* _i, AZUL_KEY _k, KeyEvents _e) { _i->KeyRegistration(_k, _e); }
		static void KeyDeregistration(Inputable* _i, AZUL_KEY _k, KeyEvents _e) { _i->KeyDeregistration(_k, _e); }
	};
};

#endif _DrawableAttorney
