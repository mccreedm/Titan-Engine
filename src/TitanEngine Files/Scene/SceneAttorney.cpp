//SceneAttorney.cpp
//MM 2026

//made this a separate file for legibility


#include "SceneAttorney.h"
#include "Scene.h"
#include "../GameObject/Drawable/Drawable.h"
#include "../GameObject/Updatable/Updatable.h"
#include "../GameObject/Alarmable/Alarmable.h"
#include "../Collision/Collidable.h"
#include "../GameObject/Inputable/Inputable.h"
#include "../Scene/Commands/CommandBase.h"
#include "../GameObject/GameObject.h"

#include "Camera.h"
#include "AzulCore.h"
#include "SceneManager.h"
#include "../GameObject/Alarmable/AlarmableManager.h"
#include "../GameObject/Inputable/KeyEvents.h"

//SceneMgr Functions
//*-----------------------------------------------------------*
void SceneAttorney::GameLoop::Initialize(Scene* s)
{
	s->Initialize();
}

void SceneAttorney::GameLoop::SceneEnd(Scene* s)
{
	s->SceneEnd();
}

void SceneAttorney::GameLoop::Update(Scene* s)
{
	s->Update();
}

void SceneAttorney::GameLoop::Draw(Scene* s)
{
	s->Draw();
}

//Draw Functions
//*-----------------------------------------------------------*
void SceneAttorney::Draw::Register(Scene* _s, Drawable* _d)
{
	_s->Register(_d);
}

void SceneAttorney::Draw::Deregister(Scene* _s, Drawable* _d)
{
	_s->Deregister(_d);
}

void SceneAttorney::Draw::SubmitCommand(Scene* _s, CommandBase* _c)
{
	_s->SubmitCommand(_c);
}

//Update Functions
//*-----------------------------------------------------------*

void SceneAttorney::Update::Register(Scene* _s, Updatable* _u)
{
	_s->Register(_u);
}


void SceneAttorney::Update::Deregister(Scene* _s, Updatable* _u)
{
	_s->Deregister(_u);
}

void SceneAttorney::Update::SubmitCommand(Scene* _s, CommandBase* _c)
{
	_s->SubmitCommand(_c);
}

//Alarm Functions
//*-----------------------------------------------------------*
void SceneAttorney::Alarm::Register(Scene* _s, Alarmable* _a, float _t, AlarmableManager::AlarmNo alarmNo)
{
	_s->Register(_a, _t, alarmNo);
}

void SceneAttorney::Alarm::Deregister(Scene* _s, Alarmable* _a, AlarmableManager::AlarmNo alarmNo)
{
	_s->Deregister(_a, alarmNo);
}

void SceneAttorney::Alarm::SubmitCommand(Scene* _s, CommandBase* _c)
{
	_s->SubmitCommand(_c);
}

//Input Functions
//*-----------------------------------------------------------*
void SceneAttorney::Input::Register(Scene* _s, Inputable* _i, AZUL_KEY _k, KeyEvents _e)
{
	_s->Register(_i, _k, _e);
}

void SceneAttorney::Input::Deregister(Scene* _s, Inputable* _i, AZUL_KEY _k, KeyEvents _e)
{
	_s->Deregister(_i, _k, _e);
}

void SceneAttorney::Input::SubmitCommand(Scene* _s, CommandBase* _c)
{
	_s->SubmitCommand(_c);
}

//Collision Functions
//*-----------------------------------------------------------*
//void SceneAttorney::Collision::Register(Scene* _s, Collidable* _c)
//{
//	_s->Register(_c);
//}
//
//void SceneAttorney::Collision::Deregister(Scene* _s, Collidable* _c)
//{
//	_s->Deregister(_c);
//}

CollisionManager* SceneAttorney::Collision::getCollisionManager()
{
	return SceneManager::getCurrScene()->getColManager();
}

void SceneAttorney::Collision::SubmitCommand(Scene* _s, CommandBase* _c)
{
	_s->SubmitCommand(_c);
}

//GameObject Functions
//*-----------------------------------------------------------*
void SceneAttorney::GamObject::SubmitCommand(Scene* _s, CommandBase* _c)
{
	_s->SubmitCommand(_c);
}


