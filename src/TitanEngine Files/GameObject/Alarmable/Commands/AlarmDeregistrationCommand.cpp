//ADC.cpp
//MM 2026
#include "AlarmDeregistrationCommand.h"
#include "../AlarmableAttorney.h"
//#include "../Alarmable.h"


AlarmDeregistrationCommand::AlarmDeregistrationCommand(Alarmable* _a, AlarmableManager::AlarmNo _aNo)
	:pAlarm(_a), alarmNo(_aNo)
{
}

void AlarmDeregistrationCommand::Execute()
{
	//pAlarm->AlarmDeregistration();AlarmableManager::AlarmNo _aNo
	AlarmableAttorney::Registration::AlarmDeregistration(pAlarm, alarmNo);
}