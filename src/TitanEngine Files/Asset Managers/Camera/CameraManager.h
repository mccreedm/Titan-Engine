//CameraManager
//MM 2026

#ifndef _CameraManager
#define _CameraManager

#include <Vect.h>

//we need this of course
class Camera;
class CameraManager
{
public:
	CameraManager(); 
	CameraManager(const CameraManager&) = delete; // don't need an copy constructor for this one
	CameraManager& operator=(const CameraManager&) = delete; // don't need an assignment either
	~CameraManager();

	enum class CamType
	{
		CAMERA_2D,
		CAMERA_3D,
		GODCAM
	};

	Camera* getCurrCam() { return currCamera; }
	void setCurrCam(Camera* newCam) { currCamera = newCam; }
	Camera* getCam(CamType _t = CamType::CAMERA_3D); //gets 3d by def

private:
	Camera* currCamera;
	//NEW - 2 cams, one orth and one persp
	Camera* default3DCamera;
	Camera* default2DCamera;
	Camera* godCam;

};


#endif _CameraManager