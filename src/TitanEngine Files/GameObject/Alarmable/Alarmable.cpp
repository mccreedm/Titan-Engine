//Alarmable.cpp
//MM 2026

#include "Alarmable.h"
#include "./Commands/AlarmRegistrationCommand.h"
#include "./Commands/AlarmDeregistrationCommand.h"
#include "../../Scene/SceneManager.h"
#include "../../Scene/Scene.h"
#include "../../Scene/SceneAttorney.h"


Alarmable::Alarmable()
{
	for (int i = 0; i < AlarmableManager::alarmCount; i++)
	{
		pData[i].arCmd = new AlarmRegistrationCommand(this, static_cast<AlarmableManager::AlarmNo>(i));
		pData[i].adCmd = new AlarmDeregistrationCommand(this, static_cast<AlarmableManager::AlarmNo>(i));
		pData[i].currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
	}
}

Alarmable::~Alarmable()
{
	for (int i = 0; i < AlarmableManager::alarmCount; i++)
	{
		delete pData[i].arCmd;
		delete pData[i].adCmd;
		pData[i].currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
	}
}

void Alarmable::Alarm0()
{
}

void Alarmable::Alarm1()
{
}

void Alarmable::Alarm2()
{
}

/// <summary>
/// Used by the user to register Alarm alarmNo for _t seconds. See AlarmTutorial
/// </summary>
/// <param name="alarmNo"></param>
/// <param name="_t"></param>
void Alarmable::SubmitAlarmRegistration(AlarmableManager::AlarmNo alarmNo, float _t)
{
	assert(pData[static_cast<int>(alarmNo)].currRegState == RegistrationState::CURRENTLY_DEREGISTERED);
	pData[static_cast<int>(alarmNo)].arCmd->changeTimer(_t);
	SceneAttorney::Alarm::SubmitCommand(SceneManager::getCurrScene(), pData[static_cast<int>(alarmNo)].arCmd);
	pData[static_cast<int>(alarmNo)].currRegState = RegistrationState::PENDING_REGISTRATION;
}

/// <summary>
/// Used by the user to deregister Alarm alarmNo. See AlarmTutorial
/// </summary>
/// <param name="alarmNo"></param>
/// <param name="_t"></param>
void Alarmable::SubmitAlarmDeregistration(AlarmableManager::AlarmNo alarmNo)
{
	assert(pData[static_cast<int>(alarmNo)].currRegState == RegistrationState::CURRENTLY_REGISTERED);
	SceneAttorney::Alarm::SubmitCommand(SceneManager::getCurrScene(), pData[static_cast<int>(alarmNo)].adCmd);
	pData[static_cast<int>(alarmNo)].currRegState = RegistrationState::PENDING_DEREGISTRATION;
}

void Alarmable::AlarmRegistration(AlarmableManager::AlarmNo alarmNo, float _t)
{
	assert(pData[static_cast<int>(alarmNo)].currRegState == RegistrationState::PENDING_REGISTRATION);
	SceneAttorney::Alarm::Register(SceneManager::getCurrScene(), this, _t, alarmNo);
	pData[static_cast<int>(alarmNo)].currRegState = RegistrationState::CURRENTLY_REGISTERED;
}

void Alarmable::AlarmDeregistration(AlarmableManager::AlarmNo alarmNo)
{
	assert(pData[static_cast<int>(alarmNo)].currRegState == RegistrationState::PENDING_DEREGISTRATION);
	SceneAttorney::Alarm::Deregister(SceneManager::getCurrScene(), this, alarmNo);
	pData[static_cast<int>(alarmNo)].currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
}

void Alarmable::TriggerAlarm(AlarmableManager::AlarmNo alarmNo)
{
	assert(pData[static_cast<int>(alarmNo)].currRegState == RegistrationState::CURRENTLY_REGISTERED);
	switch (alarmNo) //since its a special enum class I'm using a switch statement (also to avoid doing if alarmNo == 0, etc)
	{
	case AlarmableManager::AlarmNo::ALARM0:
		this->Alarm0();
		break;
	case AlarmableManager::AlarmNo::ALARM1:
		this->Alarm1();
		break;
	case AlarmableManager::AlarmNo::ALARM2:
		this->Alarm2();
		break;
	}
	//deregister after trigger
	//SubmitAlarmDeregistration(alarmNo);
	pData[static_cast<int>(alarmNo)].currRegState = RegistrationState::CURRENTLY_DEREGISTERED;
}