//Frigate.cpp
//MM 2026

#include "Frigate.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

Frigate::Frigate()
{
	pGObj_SpaceFrigateLight = new GraphicsObject_TextureLight(ModelManager::getModel("pModelSpaceFrigate"), ShaderManager::getShaderObj("pShaderObject_textureLight"), TextureManager::getTexture("pSpaceFrigateTex"), LightColor, LightPos);
	pGObj_SpaceshipBSphere = new GraphicsObject_WireframeConstantColor(ModelManager::getModel("pModelSphere"), ShaderManager::getShaderObj("pShaderObject_constantColor"), Blue);
	
	ShipScale.set(SCALE, 0.5f, 0.5f, 0.5f);
	ShipRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, 20, 0);
	Matrix tmp = ShipScale * ShipRotTrans;
	pGObj_SpaceFrigateLight->SetWorld(tmp);

	SubmitDrawRegistration();
	SubmitUpdateRegistration();
}

Frigate::~Frigate()
{
	SubmitDrawDeregistration();
	SubmitUpdateDeregistration();

	delete pGObj_SpaceFrigateLight;
	delete pGObj_SpaceshipBSphere;
}

void Frigate::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_SpaceFrigateLight->Render(pCam3D);
	if (BsphereToggle)
	{
		pGObj_SpaceshipBSphere->Render(pCam3D);
	}
}

void Frigate::Update()
{
	// Ship control. See also GAM 325/Week3 here: http://facweb.cs.depaul.edu/andre/GAM325/lecturenotes.html
// Ship Rotation movement (not using time-based values for simplicity)
	if (Keyboard::GetKeyState(AZUL_KEY::KEY_A))
	{
		ShipRotTrans = Matrix(ROT_Y, ShipRotAng) * ShipRotTrans;
	}
	else if (Keyboard::GetKeyState(AZUL_KEY::KEY_D))
	{
		ShipRotTrans = Matrix(ROT_Y, -ShipRotAng) * ShipRotTrans;
	}

	// Ship translation movement (not using time-based values for simplicity)
	if (Keyboard::GetKeyState(AZUL_KEY::KEY_W))
	{
		ShipRotTrans = Matrix(TRANS, Vect(0, 0, ShipTransSpeed)) * ShipRotTrans;
	}
	else if (Keyboard::GetKeyState(AZUL_KEY::KEY_A))
	{
		ShipRotTrans = Matrix(TRANS, Vect(0, 0, -ShipTransSpeed)) * ShipRotTrans;
	}

	// Spaceship adjust matrix

	Matrix world = ShipScale * ShipRotTrans;
	pGObj_SpaceFrigateLight->SetWorld(world);


	// Placing the camera relative to the spaceship
	//const Vect CamShipOffset(0, 70, -150);
	//const Vect CamLookAt(0, 0, 0); 
	// Vect vNewLookAt = CamLookAt * ShipRotTrans;		 // This moves the look-at point relative to ship's position and rotation
	//Vect vNewCamPos = CamShipOffset * ShipRotTrans;  // This moves the cam position relative to ship's position and rotation
	//Camera* pCam3D = CameraManager::getCurrCam();
	//pCam3D->setOrientAndPosition(Vect(0, 1, 0), vNewLookAt, vNewCamPos);
	//pCam3D->updateCamera();


	// Adjusting the spaceship's bounding sphere
	Vect vBSSize = pGObj_SpaceFrigateLight->getModel()->getRadius() * Vect(1, 1, 1);
	Vect vBSPos = pGObj_SpaceFrigateLight->getModel()->getCenter();

	// Adjust the Bounding Sphere's position and scale to fit the Ship's center and scale
	Matrix worldBS = Matrix(SCALE, vBSSize) * Matrix(TRANS, vBSPos) * world;

	pGObj_SpaceshipBSphere->SetWorld(worldBS);

	// Toggle the bounding sphere's visibility
	if (Keyboard::GetKeyState(AZUL_KEY::KEY_SPACE))
	{
		BsphereToggle = true;
		//DebugMsg::out("Bounding sphere: On\n");
	}
	else
	{
		BsphereToggle = false;
		//DebugMsg::out("Bounding sphere: Off\n");
	}
}

