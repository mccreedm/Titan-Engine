//DDC.h
//MM 2026

#ifndef _DrawDeregistrationCommand
#define _DrawDeregistrationCommand

#include "../../../Scene/Commands/CommandBase.h"
#include "../Drawable.h"

class Drawable;
class DrawDeregistrationCommand : public CommandBase
{
public:
	DrawDeregistrationCommand() = delete; //no need

	DrawDeregistrationCommand(Drawable* _d);
	DrawDeregistrationCommand(const DrawDeregistrationCommand&) = delete; //none for now
	DrawDeregistrationCommand& operator=(const DrawDeregistrationCommand&) = delete;
	~DrawDeregistrationCommand() = default;

	virtual void Execute() override;
	Drawable* pDraw;
private:
};

#endif _DrawDeregistrationCommand
