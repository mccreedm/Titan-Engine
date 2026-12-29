//SCB.h
//MM 2026

#ifndef _SceneChangeBase
#define _SceneChangeBase

#include "Commands/CommandBase.h"

class Scene;
class SceneChangeBase : public CommandBase
{
public:
	SceneChangeBase() = default;
	SceneChangeBase(const SceneChangeBase&) = delete; //none for now
	SceneChangeBase& operator=(const SceneChangeBase&) = delete;
	~SceneChangeBase() = default;

	virtual void Execute() = 0; //pure virtual
};

#endif _SceneChangeBase
