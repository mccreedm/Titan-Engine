//DRC.h
//MM 2026

#ifndef _DrawRegistrationCommand
#define _DrawRegistrationCommand

#include "../../../Scene/Commands/CommandBase.h"
#include "../Drawable.h"

class Drawable;
class DrawRegistrationCommand : public CommandBase
{
public:
	DrawRegistrationCommand() = delete; //no need

	DrawRegistrationCommand(Drawable* _d);
	DrawRegistrationCommand(const DrawRegistrationCommand&) = delete; //none for now
	DrawRegistrationCommand& operator=(const DrawRegistrationCommand&) = delete;
	~DrawRegistrationCommand() = default;

	virtual void Execute() override;
	Drawable* pDraw;
private:
};

#endif _DrawRegistrationCommand
