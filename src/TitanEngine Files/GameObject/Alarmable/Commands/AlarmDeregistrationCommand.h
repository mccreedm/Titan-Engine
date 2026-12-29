//ADC.h
//MM 2026

#ifndef _AlarmableDeregistrationCommand
#define _AlarmableDeregistrationCommand

#include "../../../Scene/Commands/CommandBase.h"
#include "../Alarmable.h"

class Alarmable;
class AlarmDeregistrationCommand : public CommandBase
{
public:
	AlarmDeregistrationCommand() = delete; //no need

	AlarmDeregistrationCommand(Alarmable* _a, AlarmableManager::AlarmNo _aNo);
	AlarmDeregistrationCommand(const AlarmDeregistrationCommand&) = delete; //none for now
	AlarmDeregistrationCommand& operator=(const AlarmDeregistrationCommand&) = delete;
	~AlarmDeregistrationCommand() = default;

	virtual void Execute() override;
	Alarmable* pAlarm;
private:
	AlarmableManager::AlarmNo alarmNo;
};

#endif _AlarmableDeregistrationCommand
