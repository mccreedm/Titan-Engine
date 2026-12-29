//GOEC.cpp
//MM 2026
#include "GameObjectEntryCommand.h"
#include "../GameObjectAttorney.h"

GameObjectEntryCommand::GameObjectEntryCommand(GameObject* _g)
	:gPtr(_g)
{
}

void GameObjectEntryCommand::Execute()
{
	GameObjectAttorney::Registration::ConnectToScene(gPtr);
}