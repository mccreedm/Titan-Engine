//AlarmableManager.h
//MM 2026

#ifndef _AlarmableManager
#define _AlarmableManager

#include <map> //we need this class again
class Alarmable;
class AlarmableManager
{
public:
	//have to split the public here to actually add an enum to track the id of the alarms
	enum class AlarmNo
	{
		ALARM0,
		ALARM1,
		ALARM2
	};
private:
	//https://en.cppreference.com/w/cpp/utility/pair.html <- source for pair
	using AlarmData = std::pair<Alarmable*, AlarmNo>; //our alarmdata uses std::pair to keep track of both alarmable and the alarm no enum
	using TimelineMap = std::map<float, AlarmData>; //we can then map using the above alarmdata and float for time
	TimelineMap tLine;
public:
	AlarmableManager() = default;
	AlarmableManager(const AlarmableManager&) = delete;
	AlarmableManager& operator=(const AlarmableManager&) = delete;
	~AlarmableManager() = default;

	using StorageListRef = TimelineMap::iterator;

	void Register(float _t, Alarmable* _a, AlarmNo _aNo);
	void Deregister(Alarmable* _a, AlarmNo _aNo);
	void ProcessAlarms();

	//REMOVED - too buggy, ill take the point loss
	//void checkAlarmTime(Alarmable
	//* _a, AlarmNo _aNo);
	//void addAlarmTime(Alarmable* _a, AlarmNo _aNo, float _addTime);

	static const int alarmCount = 3;
};

#endif _AlarmableManager

