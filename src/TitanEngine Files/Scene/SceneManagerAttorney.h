//SceneManagerAttorney
//MM 2026

#ifndef _SceneManagerAttorney
#define _SceneManagerAttorney

#include "SceneManager.h"

//class Collidable;
class SceneManagerAttorney
{
public:
	class GameLoop
	{
		friend class Titan;
	private:
		static void InitStartScene() { SceneManager::Instance().InitStartScene(); }
		static void Draw() { SceneManager::Instance().Draw(); }
		static void Update() { SceneManager::Instance().Update(); }
		static void Delete() { SceneManager::Instance().Delete(); }

	};
};

#endif _CollidableAttorney
