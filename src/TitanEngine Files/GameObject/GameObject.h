//GameObject.h
//MM 2026

#ifndef _GameObject
#define _GameObject

#include "./Updatable/Updatable.h"
#include "./Drawable/Drawable.h"
#include "./Alarmable/Alarmable.h"
#include "./Inputable/Inputable.h"
#include "../Collision/Collidable.h"
#include "RegistrationState.h"

class GameObjectEntryCommand;
class GameObjectExitCommand;
class GameObject : public Drawable, public Updatable, public Alarmable, public Inputable, public Collidable
{
public:
	GameObject();
	GameObject(const GameObject&) = delete; //none for now
	GameObject& operator=(const GameObject&) = delete;
	virtual ~GameObject();

	void SubmitEntry();
	void SubmitExit();
private:
	friend class GameObjectAttorney;
	void ConnectToScene();
	void DisconnectFromScene();
	virtual void SceneEntry();
	virtual void SceneExit();

	RegistrationState currState;
	GameObjectEntryCommand* gEntCmd;
	GameObjectExitCommand* gExCmd;
};
#endif _GameObject