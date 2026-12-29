//SceneAttorney
//MM 2026

#ifndef _SceneAttorney
#define _SceneAttorney

class Scene;
class Drawable;
class Updatable;
//class Alarmable;
class Inputable;
//class Collidable;
//class CommandBase;
class CollisionManager;
//class GameObject;

#include "Camera.h"
#include "AzulCore.h"
#include "../Collision/CollisionManager.h"
#include "SceneManager.h"
#include "../Scene/Commands/CommandBase.h"
#include "../GameObject/Alarmable/AlarmableManager.h"
#include "../GameObject/Inputable/KeyEvents.h"

class SceneAttorney
{
public:
	class GameLoop
	{
		friend class SceneManager;
	private:
		static void Initialize(Scene* s);
		static void SceneEnd(Scene* s);
		static void Update(Scene* s);
		static void Draw(Scene* s);
	};

public:
	class Draw
	{
		friend class Drawable;
	private:
		static void Register(Scene* _s, Drawable* _d);
		static void Deregister(Scene* _s, Drawable* _d);
		//for some reason we need this one in all three... I'm assuming because cmdbase is a base class
		static void SubmitCommand(Scene* _s, CommandBase* _c);

	};

public:
	class Update
	{
		friend class Updatable;
	private:
		static void Register(Scene* _s, Updatable* _u);
		static void Deregister(Scene* _s, Updatable* _u);
		//for some reason we need this one in all three... I'm assuming because cmdbase is a base class
		static void SubmitCommand(Scene* _s, CommandBase* _c);

	};

public:
	class Alarm
	{
		friend class Alarmable;
	private:
		static void Register(Scene* _s, Alarmable* _a, float _t, AlarmableManager::AlarmNo alarmNo);
		static void Deregister(Scene* _s, Alarmable* _a, AlarmableManager::AlarmNo alarmNo);
		//for some reason we need this one in all three... I'm assuming because cmdbase is a base class
		static void SubmitCommand(Scene* _s, CommandBase* _c);

	};
public:
	class Input
	{
		friend class Inputable;
	private:
		static void Register(Scene* _s, Inputable* _i, AZUL_KEY _k, KeyEvents _e);
		static void Deregister(Scene* _s, Inputable* _i, AZUL_KEY _k, KeyEvents _e);
		static void SubmitCommand(Scene* _s, CommandBase* _c);
	};
public:
	class Collision
	{
		friend class Collidable;
	private:
		static CollisionManager* getCollisionManager();
		//static void Register(Scene* _s, Collidable* _c);
		//static void Deregister(Scene* _s, Collidable* _c);
		static void SubmitCommand(Scene* _s, CommandBase* _c);
	};
public:
	class GamObject
	{
		friend class GameObject;
	private:
		static void SubmitCommand(Scene* _s, CommandBase* _c);
	};
};

#endif _SceneAttorney
