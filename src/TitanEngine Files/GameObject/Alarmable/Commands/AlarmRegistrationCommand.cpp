//ARC.cpp
//MM 2026
#include "AlarmRegistrationCommand.h"
//#include "../Alarmable.h"
#include "../AlarmableAttorney.h"


AlarmRegistrationCommand::AlarmRegistrationCommand(Alarmable* _a, AlarmableManager::AlarmNo _aNo)
	:pAlarm(_a), alarmNo(_aNo)
{
}

void AlarmRegistrationCommand::Execute()
{
	AlarmableAttorney::Registration::AlarmRegistration(pAlarm, alarmNo, timer);
	//pAlarm->AlarmRegistration(timer);
}