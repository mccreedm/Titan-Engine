//ScreenLogAttorney
//MM 2026

#ifndef _ScreenLogAttorney
#define _ScreenLogAttorney

#include "ScreenLog.h"

//class Collidable;
class ScreenLogAttorney
{
public:
	class GameLoop
	{
		friend class Titan;
	private:
		static void Render() { ScreenLog::Instance().Render(); }
		static void Delete() { ScreenLog::Delete(); }

	};
};

#endif _CollidableAttorney
