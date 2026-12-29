//UDC.h
//MM 2026

#ifndef _UpdateDeregistrationCommand
#define _UpdateDeregistrationCommand

#include "../../../Scene/Commands/CommandBase.h"
#include "../Updatable.h"

class Updatable;
class UpdateDeregistrationCommand : public CommandBase
{
public:
	UpdateDeregistrationCommand() = delete; //no need

	UpdateDeregistrationCommand(Updatable* _u);
	UpdateDeregistrationCommand(const UpdateDeregistrationCommand&) = delete; //none for now
	UpdateDeregistrationCommand& operator=(const UpdateDeregistrationCommand&) = delete;
	~UpdateDeregistrationCommand() = default;

	virtual void Execute() override;
	Updatable* pUp;
private:
};

#endif _UpdateDeregistrationCommand
