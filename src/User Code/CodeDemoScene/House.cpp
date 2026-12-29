//House.cpp
//MM 2026

#include "House.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"

//for this time's scene switch test
#include "SceneSwitch.h"

House::House()
{
	pGObj_House = new GraphicsObject_TextureLight(ModelManager::getModel("pHouseTmp"), ShaderManager::getShaderObj("pShaderObject_textureLight"), TextureManager::getTexture("pHouseText"), LightColor, LightPos);
	pGObj_SpaceshipBSphere = new GraphicsObject_WireframeConstantColor(ModelManager::getModel("pModelSphere"), ShaderManager::getShaderObj("pShaderObject_constantColor"), Blue);

	ShipScale.set(SCALE, 1.0f, 1.0f, 1.0f);
	ShipRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, 20, 0);
	Matrix tmp = ShipScale * ShipRotTrans;
	pGObj_House->SetWorld(tmp);

	SubmitDrawRegistration();
	SubmitUpdateRegistration();

	SubmitKeyRegistration(AZUL_KEY::KEY_W, KeyEvents::KEY_PRESS);
	SubmitKeyRegistration(AZUL_KEY::KEY_S, KeyEvents::KEY_PRESS);
	SubmitKeyRegistration(AZUL_KEY::KEY_A, KeyEvents::KEY_PRESS);
	SubmitKeyRegistration(AZUL_KEY::KEY_D, KeyEvents::KEY_PRESS);
	SetCollidableGroup<House>();
	SubmitCollisionRegistration();

	//to switch scene
	SubmitKeyRegistration(AZUL_KEY::KEY_U, KeyEvents::KEY_PRESS);
}

House::~House()
{
	SubmitDrawDeregistration();
	SubmitUpdateDeregistration();
	SubmitKeyDeregistration(AZUL_KEY::KEY_W, KeyEvents::KEY_PRESS);
	SubmitKeyDeregistration(AZUL_KEY::KEY_S, KeyEvents::KEY_PRESS);
	SubmitKeyDeregistration(AZUL_KEY::KEY_A, KeyEvents::KEY_PRESS);
	SubmitKeyDeregistration(AZUL_KEY::KEY_D, KeyEvents::KEY_PRESS);
	SubmitCollisionDeregistration();

	//to switch scene
	SubmitKeyDeregistration(AZUL_KEY::KEY_U, KeyEvents::KEY_PRESS);


	delete pGObj_House;
	delete pGObj_SpaceshipBSphere;
}

void House::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_House->Render(pCam3D);
	if (BsphereToggle)
	{
		pGObj_SpaceshipBSphere->Render(pCam3D);
	}
}

void House::KeyPressed(AZUL_KEY _k)
{
	switch (_k)
	{
	case AZUL_KEY::KEY_W:
		ShipRotTrans = Matrix(TRANS, Vect(0, 0, ShipTransSpeed)) * ShipRotTrans;
		break;
	case AZUL_KEY::KEY_S:
		ShipRotTrans = Matrix(TRANS, Vect(0, 0, -ShipTransSpeed)) * ShipRotTrans;
		break;
	case AZUL_KEY::KEY_A:
		ShipRotTrans = Matrix(ROT_Y, ShipRotAng) * ShipRotTrans;
		break;
	case AZUL_KEY::KEY_D:
		ShipRotTrans = Matrix(ROT_Y, -ShipRotAng) * ShipRotTrans;
		break;
	case AZUL_KEY::KEY_U:
		SceneManager::SetNextScene(new SceneSwitch);
	}
}

void House::Update()
{
	Matrix world = ShipScale * ShipRotTrans;
	pGObj_House->SetWorld(world);


	// Adjusting the spaceship's bounding sphere
	Vect vBSSize = pGObj_House->getModel()->getRadius() * Vect(1, 1, 1);
	Vect vBSPos = pGObj_House->getModel()->getCenter();

	// Adjust the Bounding Sphere's position and scale to fit the Ship's center and scale
	Matrix worldBS = Matrix(SCALE, vBSSize) * Matrix(TRANS, vBSPos) * world;

	pGObj_SpaceshipBSphere->SetWorld(worldBS);

	// Toggle the bounding sphere's visibility
	if (Keyboard::GetKeyState(AZUL_KEY::KEY_SPACE))
	{
		BsphereToggle = true;
	}
	else
	{
		BsphereToggle = false;
	}
}

void House::UpdateCamera(Camera* pCam3D)
{
	// Placing the camera relative to the spaceship
	const Vect CamShipOffset(0, 70, -150);
	const Vect CamLookAt(0, 0, 0);
	Vect vNewLookAt = CamLookAt * ShipRotTrans;		 // This moves the look-at point relative to ship's position and rotation
	Vect vNewCamPos = CamShipOffset * ShipRotTrans;  // This moves the cam position relative to ship's position and rotation
	pCam3D->setOrientAndPosition(Vect(0, 1, 0), vNewLookAt, vNewCamPos);
	pCam3D->updateCamera();
}

