//DDC.cpp
//MM 2026
#include "DrawDeregistrationCommand.h"
#include "../DrawableAttorney.h"
#include "../../../Scene/SceneManager.h"
#include "../../../Scene/Scene.h"


DrawDeregistrationCommand::DrawDeregistrationCommand(Drawable* _d)
	:pDraw(_d)
{
}

void DrawDeregistrationCommand::Execute()
{
	DrawableAttorney::Registration::SceneDeregistration(pDraw);
	//pDraw->SceneDeregistration();
}