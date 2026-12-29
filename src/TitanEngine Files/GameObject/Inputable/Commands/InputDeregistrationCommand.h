//IDC.h
//MM 2026

#ifndef _InputDeregistrationCommand
#define _InputDeregistrationCommand

#include "../Inputable.h"
#include "../../../Scene/Commands/CommandBase.h"
#include "../KeyEvents.h"
#include "AzulCore.h"

class Inputable;
class InputDeregistrationCommand : public CommandBase
{
public:
	InputDeregistrationCommand() = delete; //no need

	InputDeregistrationCommand(Inputable* _i, AZUL_KEY _k, KeyEvents _e);
	InputDeregistrationCommand(const InputDeregistrationCommand&) = delete; //none for now
	InputDeregistrationCommand& operator=(const InputDeregistrationCommand&) = delete;
	~InputDeregistrationCommand() = default;

	virtual void Execute() override;
private:
	Inputable* pInput;
	AZUL_KEY storedKey;
	KeyEvents keyAction;
};

#endif _InputDeregistrationCommand
