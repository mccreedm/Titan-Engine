//SCS.h
//MM 2026

#ifndef _SceneChangeStrategy
#define _SceneChangeStrategy

#include "SceneChangeBase.h"

class Scene;
class SceneChangeStrategy : public SceneChangeBase
{
public:
	SceneChangeStrategy() = default;
	SceneChangeStrategy(const SceneChangeStrategy&) = delete; //none for now
	SceneChangeStrategy& operator=(const SceneChangeStrategy&) = delete;
	~SceneChangeStrategy() = default;

	void setScene(Scene* _s) { nextScene = _s; }
	virtual void Execute() override;

private:
	Scene* nextScene;
};

#endif _SceneChangeStrategy
