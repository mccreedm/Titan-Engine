	//GodCamController
	//MM 2026

	#include "GodCamController.h"
	#include "../../Scene/SceneManager.h"
	#include "../../Scene/Scene.h"

	GodCamController::GodCamController()
	{
		SubmitUpdateRegistration();
	}

	GodCamController::~GodCamController()
	{
		SubmitUpdateDeregistration();
	}

	/// <summary>
	/// \ingroup Camera CameraManager
	/// Updates the GodCam.
	/// </summary>
	void GodCamController::Update()
	{
		CameraManager* pCamManager = SceneManager::getCurrScene()->getCamManager();
		if (pCamManager->getCurrCam() != pCamManager->getCam(CameraManager::CamType::GODCAM)) return;

		pCam = pCamManager->getCurrCam();

		float speed = 2.5f;

		Vect pos, dir, up, right;

		pCam->getPos(pos);
		pCam->getDir(dir);
		pCam->getUp(up);
		pCam->getRight(right);

		if (Keyboard::GetKeyState(AZUL_KEY::KEY_W))
		{
			pos += dir * speed;
		}

		if (Keyboard::GetKeyState(AZUL_KEY::KEY_A))
		{
			pos -= right * speed;
		}

		if (Keyboard::GetKeyState(AZUL_KEY::KEY_S))
		{
			pos -= dir * speed;
		}

		if (Keyboard::GetKeyState(AZUL_KEY::KEY_D))
		{
			pos += right * speed;
		}

		pCam->setOrientAndPosition(up, pos + dir, pos);
		pCam->updateCamera();

	}