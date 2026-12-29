//Alarmable.h
//MM 2026

#ifndef _Alarmable
#define _Alarmable

#include "AlarmableManager.h"
#include "../RegistrationState.h"
class AlarmRegistrationCommand;
class AlarmDeregistrationCommand;
class Alarmable
{
public:
	Alarmable();
	Alarmable(const Alarmable&) = delete; //none for now
	Alarmable& operator=(const Alarmable&) = delete;
	virtual ~Alarmable();

protected:
	void SubmitAlarmRegistration(AlarmableManager::AlarmNo alarmNo, float _t);
	void SubmitAlarmDeregistration(AlarmableManager::AlarmNo alarmNo);

private:
	friend class AlarmableAttorney;

	//Alarms
	virtual void Alarm0();
	virtual void Alarm1();
	virtual void Alarm2();

	struct RegistrationData
	{
		AlarmRegistrationCommand* arCmd;
		AlarmDeregistrationCommand* adCmd;
		AlarmableManager::StorageListRef pRef;
		RegistrationState currRegState;
	};
	RegistrationData pData[AlarmableManager::alarmCount];

	//to get/set position in queue - putting these in the header since they're simple
	void setStorageLR(AlarmableManager::AlarmNo alarmNo, AlarmableManager::StorageListRef sRef) { pData[static_cast<int>(alarmNo)].pRef = sRef; }
	AlarmableManager::StorageListRef getStoragePos(AlarmableManager::AlarmNo alarmNo) { return pData[static_cast<int>(alarmNo)].pRef; }

	void TriggerAlarm(AlarmableManager::AlarmNo alarmNo);
	void AlarmRegistration(AlarmableManager::AlarmNo alarmNo, float _t);
	void AlarmDeregistration(AlarmableManager::AlarmNo alarmNo);
};

#endif _Alarmable

