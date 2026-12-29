//IDC.cpp
//MM 2026
#include "InputDeregistrationCommand.h"
#include "../InputableAttorney.h"

InputDeregistrationCommand::InputDeregistrationCommand(Inputable* _i, AZUL_KEY _k, KeyEvents _e)
	:pInput(_i), storedKey(_k), keyAction(_e)
{
}

void InputDeregistrationCommand::Execute()
{
	InputableAttorney::Registration::KeyDeregistration(pInput, storedKey, keyAction);
}