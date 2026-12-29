//SRB.cpp
//MM 2026

#include "SceneRegistrationBroker.h"
#include "CommandBase.h"

void SceneRegistrationBroker::executeCommands()
{
	for (CommandBase* c : cmdList)
	{
		c->Execute();
	}
	cmdList.clear(); //clear for next set of commands
}

