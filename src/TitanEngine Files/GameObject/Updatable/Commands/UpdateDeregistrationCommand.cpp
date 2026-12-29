//UDC.cpp
//MM 2026
#include "UpdateDeregistrationCommand.h"
#include "../Updatable.h"
#include "../../../Scene/SceneManager.h"
#include "../../../Scene/Scene.h"
#include "../UpdatableAttorney.h"


UpdateDeregistrationCommand::UpdateDeregistrationCommand(Updatable* _u)
	:pUp(_u)
{
}

void UpdateDeregistrationCommand::Execute()
{
	UpdatableAttorney::Registration::SceneDeregistration(pUp);
	//pUp->SceneDeregistration();
}