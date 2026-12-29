//SceneNull.h
//MM 2026

#ifndef _SceneNull
#define _SceneNull

//includes
#include "Scene.h"
class SceneNull : public Scene
{
public:
	SceneNull() = default;
	SceneNull(const Scene&) = delete; //none for now
	SceneNull& operator=(const SceneNull&) = delete;
	virtual ~SceneNull() = default;

	virtual void Initialize() {};
	virtual void SceneEnd() {};

};


#endif _Scene