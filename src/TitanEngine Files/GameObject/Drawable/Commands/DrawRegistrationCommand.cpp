//DRC.cpp
//MM 2026
#include "DrawRegistrationCommand.h"
#include "../DrawableAttorney.h"
#include "../../../Scene/SceneManager.h"
#include "../../../Scene/Scene.h"


DrawRegistrationCommand::DrawRegistrationCommand(Drawable* _d)
	:pDraw(_d)
{
}

void DrawRegistrationCommand::Execute()
{
	//pDraw->SceneRegistration();
	DrawableAttorney::Registration::SceneRegistration(pDraw);
}