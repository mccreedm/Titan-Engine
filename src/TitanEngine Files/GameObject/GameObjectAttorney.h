//GameObjectAttorney
//MM 2026

#ifndef _GameObjectAttorney
#define _GameObjectAttorney

#include "GameObject.h"

class GameObjectAttorney
{
public:
	class Registration
	{
		friend class GameObjectEntryCommand;
		friend class GameObjectExitCommand;
	private:
		static void ConnectToScene(GameObject* _g) { _g->ConnectToScene(); }
		static void DisconnectFromScene(GameObject* _g) { _g->DisconnectFromScene(); }

	};
};

#endif _GameObjectAttorney
