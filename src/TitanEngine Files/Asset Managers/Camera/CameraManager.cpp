// CameraManager
// mm 2026

#include "CameraManager.h"
#include "Camera.h"
#include "../../Titan.h"
#include <iostream>

/// <summary>
/// \brief Called on Scene creation.
/// \ingroup ASSETMANAGERS
/// 
/// The CameraManager's constructor initializes all of the camera pointers under its control to nullptr. It then
/// initializes both the perspective and orthographic cameras, setting the current cam ptr to the 3D camera afterwards.
/// The function uses the camera's type enum class to determine the camera type. The viewport and perspective variables are then set.
/// Several temp vects are created to position the cameras - upCam vects to determine vertical direction, posCam vects to determine
/// the camera's actual position, and lookAtCam vects to determine where the camera is facing.
/// 
/// </summary>
CameraManager::CameraManager()
	:currCamera(nullptr), default3DCamera(nullptr), default2DCamera(nullptr)
{
	//do default 3D first...
	default3DCamera = new Camera(Camera::Type::PERSPECTIVE_3D);
	default3DCamera->setViewport(0, 0, Titan::GetWidth(), Titan::GetHeight());
	default3DCamera->setPerspective(35.0f, float(Titan::GetWidth()) / float(Titan::GetHeight()), 1.0f, 5000.0f);

	// Orient 3D Camera
	Vect up3DCam(0.0f, 1.0f, 0.0f);
	Vect pos3DCam(50.0f, 50.0f, 150.0f);
	Vect lookAt3DCam(0.0f, 0.0f, 0.0f);
	default3DCamera->setOrientAndPosition(up3DCam, lookAt3DCam, pos3DCam);
	default3DCamera->updateCamera();  // Note: if the camera moves/changes, we need to call update again

	//then do default 2D camera...
	default2DCamera = new Camera(Camera::Type::ORTHOGRAPHIC_2D);
	assert(default2DCamera);

	default2DCamera->setViewport(0, 0, Titan::GetWidth(), Titan::GetHeight());
	default2DCamera->setOrthographic(-0.5f * Titan::GetWidth(), 0.5f * Titan::GetWidth(), -0.5f * Titan::GetHeight(), 0.5f * Titan::GetHeight(), 1.0f, 1000.0f);

	// Orient Camera
	Vect up2DCam(0.0f, 1.0f, 0.0f);
	Vect pos2DCam(0.0f, 0.0f, 0.0f);
	Vect lookAt2DCam(0.0f, 0.0f, -1.0f);
	default2DCamera->setOrientAndPosition(up2DCam, lookAt2DCam, pos2DCam);

	default2DCamera->updateCamera();  // Again, if we change anythign about the camera, we need to call update again

	//...then set current = default
	currCamera = default3DCamera;

	godCam = new Camera(Camera::Type::PERSPECTIVE_3D);
	godCam->setViewport(0, 0, Titan::GetWidth(), Titan::GetHeight());
	godCam->setPerspective(35.0f, float(Titan::GetWidth()) / float(Titan::GetHeight()), 1.0f, 5000.0f);

	Vect upGodCam(0.0f, 1.0f, 0.0f);
	Vect posGodCam(0.0f, 50.0f, 200.0f);
	Vect lookAtGodCam(0.0f, 0.0f, 0.0f);

	godCam->setOrientAndPosition(upGodCam, lookAtGodCam, posGodCam);
	godCam->updateCamera();
}

/// <summary>
/// \ingroup ASSETMANAGERS
/// 
/// Returns a camera. Takes the CameraManager's enum class CamType as a parameter to utilize within the switch statement.
/// 
/// </summary>
Camera* CameraManager::getCam(CamType _t)
{
	switch(_t)
	{
	case CamType::CAMERA_3D:
		return default3DCamera;
	case CamType::CAMERA_2D:
		return default2DCamera;
	case CamType::GODCAM:
		return godCam;
	default:
		return nullptr; //so it doesnt explode because ctrl paths
	}
}

/// <summary>
/// \ingroup ASSETMANAGERS
/// 
/// Deletes both cameras. currCamera is just a pointer, so it isn't deleted.
/// 
/// </summary>
CameraManager::~CameraManager()
{
	delete default3DCamera;
	delete default2DCamera;
	delete godCam;
}
