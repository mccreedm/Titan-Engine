//IRC.h
//MM 2026

#ifndef _InputRegistrationCommand
#define _InputRegistrationCommand

#include "../Inputable.h"
#include "../../../Scene/Commands/CommandBase.h"
#include "../KeyEvents.h"
#include "AzulCore.h"

class Inputable;
class InputRegistrationCommand : public CommandBase
{
public:
	InputRegistrationCommand() = delete; //no need

	InputRegistrationCommand(Inputable* _i, AZUL_KEY _k, KeyEvents _e);
	InputRegistrationCommand(const InputRegistrationCommand&) = delete; //none for now
	InputRegistrationCommand& operator=(const InputRegistrationCommand&) = delete;
	~InputRegistrationCommand() = default;

	virtual void Execute() override;
private:
	Inputable* pInput;
	AZUL_KEY storedKey;
	KeyEvents keyAction;
};

#endif _InputRegistrationCommand
