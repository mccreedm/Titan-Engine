//GodCamController
//MM 2026

#ifndef _GodCamController
#define _GodCamController

#include <Vect.h>
#include "../../GameObject/Inputable/Inputable.h"
#include "../../GameObject/Updatable/Updatable.h"

class GodCamController : public Updatable
{
public:
	GodCamController();
	GodCamController(const GodCamController&) = delete; // don't need an copy constructor for this one
	GodCamController& operator=(const GodCamController&) = delete; // don't need an assignment either
	~GodCamController();

	void Update();

private:
	Camera* pCam;
};


#endif _GodCamController