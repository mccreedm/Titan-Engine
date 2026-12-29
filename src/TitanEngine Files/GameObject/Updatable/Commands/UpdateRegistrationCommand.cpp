//URC.cpp
//MM 2026
#include "UpdateRegistrationCommand.h"
#include "../UpdatableAttorney.h"

UpdateRegistrationCommand::UpdateRegistrationCommand(Updatable* _u)
	:pUp(_u)
{
}

void UpdateRegistrationCommand::Execute()
{
	UpdatableAttorney::Registration::SceneRegistration(pUp);
	//pUp->SceneRegistration();
}