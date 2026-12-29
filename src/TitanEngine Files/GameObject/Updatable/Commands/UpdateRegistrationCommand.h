//URC.h
//MM 2026

#ifndef _UpdateRegistrationCommand
#define _UpdateRegistrationCommand

#include "../../../Scene/Commands/CommandBase.h"
#include "../Updatable.h"

class Updatable;
class UpdateRegistrationCommand : public CommandBase
{
public:
	UpdateRegistrationCommand() = delete; //no need

	UpdateRegistrationCommand(Updatable* _u);
	UpdateRegistrationCommand(const UpdateRegistrationCommand&) = delete; //none for now
	UpdateRegistrationCommand& operator=(const UpdateRegistrationCommand&) = delete;
	~UpdateRegistrationCommand() = default;

	virtual void Execute() override;
	Updatable* pUp;
private:
};

#endif _UpdateRegistrationCommand
