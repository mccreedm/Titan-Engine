//TimeAttorney
//MM 2026

#ifndef _TimeAttorney
#define _TimeAttorney

#include "../../Titan.h"

class TimeAttorney
{
public:
	class GameLoop
	{
	private:
		friend class TimeManager;
		static float GetTime() { return Titan::GetTime(); }
	};
};

#endif _TimeAttorney
