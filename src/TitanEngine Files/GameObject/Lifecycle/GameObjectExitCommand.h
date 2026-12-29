//GOEC.h
//MM 2026

#ifndef _GameObjectExitCommand
#define _GameObjectExitCommand

#include "../../Scene/Commands/CommandBase.h"
#include "../GameObject.h"

class GameObject;
class GameObjectExitCommand : public CommandBase
{
public:
	GameObjectExitCommand() = delete; //no need

	GameObjectExitCommand(GameObject* _g);
	GameObjectExitCommand(const GameObjectExitCommand&) = delete; //none for now
	GameObjectExitCommand& operator=(const GameObjectExitCommand&) = delete;
	~GameObjectExitCommand() = default;

	virtual void Execute() override;
private:
	GameObject* gPtr;
};

#endif _GameObjectExitCommand
