//ARC.h
//MM 2026

#ifndef _AlarmableRegistrationCommand
#define _AlarmableRegistrationCommand

#include "../../../Scene/Commands/CommandBase.h"
#include "../Alarmable.h"

class Alarmable;
class AlarmRegistrationCommand : public CommandBase
{
public:
	AlarmRegistrationCommand() = delete; //no need

	AlarmRegistrationCommand(Alarmable* _a, AlarmableManager::AlarmNo _aNo);
	AlarmRegistrationCommand(const AlarmRegistrationCommand&) = delete; //none for now
	AlarmRegistrationCommand& operator=(const AlarmRegistrationCommand&) = delete;
	~AlarmRegistrationCommand() = default;

	void changeTimer(float _t) { timer = _t; }
	virtual void Execute() override;
	Alarmable* pAlarm;
private:
	float timer;
	AlarmableManager::AlarmNo alarmNo;
};

#endif _DrawRegistrationCommand
