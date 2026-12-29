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
		static void Draw(Drawable* _d) { _a->TriggerAlarm(); }
	};

public:
	class Registration
	{
		friend class AlarmRegistrationCommand;
		friend class AlarmDeregistrationCommand;
	private:
		static void AlarmRegistration(Drawable* _a, float _t) { _a->AlarmRegistration(_t); }
		static void AlarmDeregistration(Drawable* _a) { _a->AlarmDeregistration(); }

	};
};

#endif _DrawableAttorney
