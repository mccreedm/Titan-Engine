//GOEC.cpp
//MM 2026
#include "GameObjectExitCommand.h"
#include "../GameObjectAttorney.h"

GameObjectExitCommand::GameObjectExitCommand(GameObject* _g)
	:gPtr(_g)
{
}

void GameObjectExitCommand::Execute()
{
	GameObjectAttorney::Registration::DisconnectFromScene(gPtr);
}