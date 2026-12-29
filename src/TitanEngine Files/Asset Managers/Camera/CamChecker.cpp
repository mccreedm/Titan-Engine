//CamChecker
//MM 2026

#include "CamChecker.h"
#include "../../Scene/SceneManager.h"
#include "../../Scene/Scene.h"

CamChecker::CamChecker()
{
	SubmitKeyRegistration(AZUL_KEY::KEY_F1, KeyEvents::KEY_PRESS);
	SubmitKeyRegistration(AZUL_KEY::KEY_F2, KeyEvents::KEY_PRESS);
}

CamChecker::~CamChecker()
{
	SubmitKeyDeregistration(AZUL_KEY::KEY_F1, KeyEvents::KEY_PRESS);
	SubmitKeyDeregistration(AZUL_KEY::KEY_F2, KeyEvents::KEY_PRESS);
}

void CamChecker::KeyPressed(AZUL_KEY _k)
{
	CameraManager* pCamManager = SceneManager::getCurrScene()->getCamManager();
	switch (_k)
	{
	case AZUL_KEY::KEY_F1:
		pCamManager->setCurrCam(pCamManager->getCam(CameraManager::CamType::GODCAM));
		break;
	case AZUL_KEY::KEY_F2:
		pCamManager->setCurrCam(pCamManager->getCam(CameraManager::CamType::CAMERA_3D));
		break;
	}
}