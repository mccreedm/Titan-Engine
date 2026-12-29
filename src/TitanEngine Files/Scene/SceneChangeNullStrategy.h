//SCN.h
//MM 2026

#ifndef _SceneChangeNullStrategy
#define _SceneChangeNullStrategy

#include "SceneChangeBase.h"

class Scene;
class SceneChangeNullStrategy : public SceneChangeBase
{
public:
	SceneChangeNullStrategy() = default;
	SceneChangeNullStrategy(const SceneChangeNullStrategy&) = delete; //none for now
	SceneChangeNullStrategy& operator=(const SceneChangeNullStrategy&) = delete;
	~SceneChangeNullStrategy() = default;

	virtual void Execute() override; //going to do nothing

private:
	Scene* nextScene;
};

#endif _SceneChangeNullStrategy
