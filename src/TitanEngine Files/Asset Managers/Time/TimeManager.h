//TimeManager.h
//MM 2026

#ifndef _TimeManager
#define _TimeManager

#include "TimeAttorney.h"
#include "FreezeFrame/FreezeTime.h"

class TimeManager
{
private:
	static TimeManager* ptrInstance; //our instance

	TimeManager(); // this is private
	TimeManager(const TimeManager&) = delete; // don't need an copy constructor for this one
	TimeManager& operator=(const TimeManager&) = delete; // don't need an assignment either
	virtual ~TimeManager() = default;

	static TimeManager& Instance() //our access reference
	{
		if (ptrInstance == nullptr)
			ptrInstance = new TimeManager();
		return *ptrInstance;
	};

	float currTime;
	float frameTime;
	float prevTime;
	float gameTime;

	float privGetFrameTime() const { return frameTime; }
	float privGetTime() const { return currTime; }
	void privProcessTime(float sys_time);

	float privGetGameTime() const { return gameTime; }
	//void privSetGameTime();

	FreezeTime fT;

public:

	static float getFrameTime() { return Instance().privGetFrameTime(); }
	static float getTime() { return Instance().privGetTime(); }
	static void processTime() { Instance().privProcessTime(TimeAttorney::GameLoop::GetTime()); }
	static float getGameTime() { return Instance().privGetGameTime(); }
	//static void setGameTime() { return Instance().privSetGameTime(); }

	static void Delete();
};

#endif _TimeManager
