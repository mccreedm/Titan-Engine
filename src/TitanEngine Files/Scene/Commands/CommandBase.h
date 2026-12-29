//CommandBase.h
//MM 2026

#ifndef _CommandBase
#define _CommandBase

class CommandBase
{
public:
	CommandBase() = default;
	CommandBase(const CommandBase&) = delete;
	CommandBase& operator=(const CommandBase&) = delete;
	~CommandBase() = default;

	virtual void Execute() = 0; //pure virtual - every derived class MUST have this function

private:
};

#endif CommandBase
