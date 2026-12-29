//SRB.h
//MM 2026

#ifndef _SceneRegistrationBroker
#define _SceneRegistrationBroker

#include <list>
class CommandBase;
class SceneRegistrationBroker
{
private:
	using CommandList = std::list<CommandBase*>;
	CommandList cmdList;
public:
	SceneRegistrationBroker() = default;
	SceneRegistrationBroker(const SceneRegistrationBroker&) = delete;
	SceneRegistrationBroker& operator=(const SceneRegistrationBroker&) = delete;
	~SceneRegistrationBroker() = default;

	void addCommand(CommandBase* _c) { cmdList.push_back(_c); }
	void executeCommands();
};

#endif _SceneRegistrationBroker
