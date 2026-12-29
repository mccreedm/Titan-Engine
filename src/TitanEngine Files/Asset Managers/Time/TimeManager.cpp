//TimeManager.cpp
//MM 2026

#include "TimeManager.h"
#include "AzulCore.h"
#include "TimeAttorney.h"
#include "FreezeFrame/FreezeTime.h"

TimeManager* TimeManager::ptrInstance = nullptr;

TimeManager::TimeManager()
{
	prevTime = TimeAttorney::GameLoop::GetTime();
	currTime = prevTime;
	frameTime = 0.0f;
	gameTime = prevTime;
}

void TimeManager::Delete()
{
	if (ptrInstance != nullptr)
	{
		delete ptrInstance;
		ptrInstance = nullptr;
	}
}

/// <summary>
/// Called through the processTime wrapper in the Titan.cpp file.
/// </summary>
void TimeManager::privProcessTime(float sys_time)
{
	currTime = sys_time;
	frameTime = currTime - prevTime;
	prevTime = currTime;
	gameTime = fT.ComputeGameTime(gameTime);
	//DebugMsg::out("The time is now: %f seconds\n", currTime);
}