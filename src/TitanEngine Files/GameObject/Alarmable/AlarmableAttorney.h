//AlarmableAttorney
//MM 2026

#ifndef _AlarmableAttorney
#define _AlarmableAttorney

#include "Alarmable.h"

class AlarmableAttorney
{
public:
	class GameLoop
	{
	private:
		friend class AlarmableManager;
		static void TriggerAlarm(Alarmable* _a, AlarmableManager::AlarmNo _alarmNo) { _a->TriggerAlarm(_alarmNo); }
		static void setStorageLR(Alarmable* _a, AlarmableManager::AlarmNo _alarmNo, AlarmableManager::StorageListRef _sRef) { _a->setStorageLR(_alarmNo, _sRef); }
		static AlarmableManager::StorageListRef getStoragePos(Alarmable* _a, AlarmableManager::AlarmNo _alarmNo) { return _a->getStoragePos(_alarmNo); }
	};	

public:
	class Registration
	{
		friend class AlarmRegistrationCommand;
		friend class AlarmDeregistrationCommand;
		private:
		static void AlarmRegistration(Alarmable* _a, AlarmableManager::AlarmNo _aNo, float _t) { _a->AlarmRegistration(_aNo, _t); }
		static void AlarmDeregistration(Alarmable* _a, AlarmableManager::AlarmNo _aNo) { _a->AlarmDeregistration(_aNo); }

	};
};

#endif _AlarmableAttorney
