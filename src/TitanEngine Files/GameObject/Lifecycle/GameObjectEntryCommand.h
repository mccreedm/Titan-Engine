//GOEC.h
//MM 2026

#ifndef _GameObjectEntryCommand
#define _GameObjectEntryCommand

#include "../../Scene/Commands/CommandBase.h"
#include "../GameObject.h"

class GameObject;
class GameObjectEntryCommand : public CommandBase
{
public:
	GameObjectEntryCommand() = delete; //no need

	GameObjectEntryCommand(GameObject* _g);
	GameObjectEntryCommand(const GameObjectEntryCommand&) = delete; //none for now
	GameObjectEntryCommand& operator=(const GameObjectEntryCommand&) = delete;
	~GameObjectEntryCommand() = default;

	virtual void Execute() override;
private:
	GameObject* gPtr;
};

#endif _GameObjectEntryCommand
