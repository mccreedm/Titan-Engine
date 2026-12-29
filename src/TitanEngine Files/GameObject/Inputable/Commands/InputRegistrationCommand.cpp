//IRC.cpp
//MM 2026
#include "InputRegistrationCommand.h"
#include "../InputableAttorney.h"

InputRegistrationCommand::InputRegistrationCommand(Inputable* _i, AZUL_KEY _k, KeyEvents _e)
	:pInput(_i), storedKey(_k), keyAction(_e)
{
}

void InputRegistrationCommand::Execute()
{
	InputableAttorney::Registration::KeyRegistration(pInput, storedKey, keyAction);
}