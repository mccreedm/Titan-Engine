//AlarmableManager.cpp
//MM 2026

#include "AlarmableManager.h"
//#include "Alarmable.h"
#include "AlarmableAttorney.h"
#include "../../Asset Managers/Time/TimeManager.h"
//#include "../../Scene/Scene.h"

void AlarmableManager::Register(float _t, Alarmable* _a, AlarmNo _aNo)
{
	//tLine[_t] = _a;
	auto itPtr = tLine.insert(std::pair<float, AlarmData>(_t + TimeManager::getTime(), AlarmData(_a, _aNo)));
	AlarmableAttorney::GameLoop::setStorageLR(_a, _aNo, itPtr.first); //.first is the iterator itself
}

void AlarmableManager::Deregister(Alarmable* _a, AlarmNo _aNo)
{
	tLine.erase(AlarmableAttorney::GameLoop::getStoragePos(_a, _aNo));
}

void AlarmableManager::ProcessAlarms()
{
	float currTime = TimeManager::getGameTime();
	TimelineMap::iterator it = tLine.begin();
	while (!tLine.empty() && (*it).first <= currTime)
	{
		//access the alarmdata section and takes both the alarmable and the alarm number
		Alarmable* aTmp = (*it).second.first;
		AlarmableManager::AlarmNo aNoTmp = (*it).second.second;
		AlarmableAttorney::GameLoop::TriggerAlarm(aTmp, aNoTmp);
		tLine.erase(it);
		it = tLine.begin();
	}
}
