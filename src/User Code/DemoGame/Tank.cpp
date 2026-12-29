//Tank.cpp
//MM 2026

#include "Tank.h"
#include "../../TitanEngine Files/Asset Managers/Shaders/ShaderManager.h"
#include "../../TitanEngine Files/Asset Managers/Textures/TextureManager.h"
#include "../../TitanEngine Files/Asset Managers/Model/ModelManager.h"
#include "../../TitanEngine Files/Asset Managers/Camera/CameraManager.h"
#include "../../TitanEngine Files/Scene/Scene.h"
#include "../../TitanEngine Files/Scene/SceneManager.h"
#include "../../TitanEngine Files/Audio Library/AudioManager.h"
#include "../../TitanEngine Files/Collision/Visualizer/Visualizer.h"
#include "../../TitanEngine Files/Collision/Visualizer/Colors.h"

#include "../../TitanEngine Files/TerrainClass/TerrainClass.h"

#include "Bullet/Bullet.h"
#include "Bullet/BulletPool.h"
#include "HUD/HUD.h"
#include "../../TitanEngine Files/Audio Library/SoundEffect.h"

//scene end
#include "../Level1/EndScreen.h"

Tank::Tank()
{
	pGObj_Tank = new GraphicsObject_TextureLight(ModelManager::getModel("pTankTmp"), ShaderManager::getShaderObj("pShaderObject_textureLight"), TextureManager::getTexture("pTankText"), LightColor, LightPos);

	TankScale.set(SCALE, 5.0f, 5.0f, 5.0f);
	TankRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, 5.0f, 0);
	Matrix tmp = TankScale * TankRotTrans;
	pGObj_Tank->SetWorld(tmp);

	//demo
	pBulletSound = AudioManager::GetSoundEffect("BulletSound");
	pBulletSound->ChangeVolume(5.0f);
	pBulletSound->ChangePitch(2.5f);
		
	//AudioManager::SetListenerLocation(TankRotTrans);

	SubmitEntry();
}

void Tank::SceneEntry()
{
	SubmitDrawRegistration();
	SubmitUpdateRegistration();

	SubmitKeyRegistration(AZUL_KEY::KEY_W, KeyEvents::KEY_PRESS);
	SubmitKeyRegistration(AZUL_KEY::KEY_S, KeyEvents::KEY_PRESS);
	SubmitKeyRegistration(AZUL_KEY::KEY_A, KeyEvents::KEY_PRESS);
	SubmitKeyRegistration(AZUL_KEY::KEY_D, KeyEvents::KEY_PRESS);
	SubmitKeyRegistration(AZUL_KEY::KEY_F, KeyEvents::KEY_PRESS);
	SetCollidableGroup<Tank>();
	SubmitCollisionRegistration();

	setColliderModel(pGObj_Tank->getModel(), VOLUME_TYPE::BSPHERE);
	Matrix tmp = TankScale * TankRotTrans;
	UpdateCollisionData(tmp);
	//temp - check if its right
	//Vect tankCen = getBSphere().getCenter();
	//DebugMsg::out("Tank BS Location: %f, %f, %f\n", tankCen.X(), tankCen.Y(), tankCen.Z());
}

void Tank::SceneExit()
{
	SubmitDrawDeregistration();
	SubmitUpdateDeregistration();
	SubmitKeyDeregistration(AZUL_KEY::KEY_W, KeyEvents::KEY_PRESS);
	SubmitKeyDeregistration(AZUL_KEY::KEY_S, KeyEvents::KEY_PRESS);
	SubmitKeyDeregistration(AZUL_KEY::KEY_A, KeyEvents::KEY_PRESS);
	SubmitKeyDeregistration(AZUL_KEY::KEY_D, KeyEvents::KEY_PRESS);
	SubmitKeyDeregistration(AZUL_KEY::KEY_F, KeyEvents::KEY_PRESS);
	SubmitCollisionDeregistration();
}

Tank::~Tank()
{
	SubmitExit();
	delete pGObj_Tank;
	//INCREDIBLY IMPORTANT: UNINIT BEFORE DELETION!!!!!!!!
	//pBulletSound->Uninit();
	//delete pBulletSound;
	//delete bPool;
}

void Tank::Draw()
{
	Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
	pGObj_Tank->Render(pCam3D);
}

void Tank::KeyPressed(AZUL_KEY _k)
{
	float moveSpeed = 0.0f;

	switch (currStatus)
	{
	case NORMAL:
		moveSpeed = ShipTransNormalSpeed;
		break;
	case SPEEDY:
		moveSpeed = ShipTransIceSpeed;
		break;
	case SLOWED:
		moveSpeed = ShipTransGrassSpeed;
		break;
	}

	switch (_k)
	{
	case AZUL_KEY::KEY_W:
		TankPrevPos = TankRotTrans;
		TankRotTrans = Matrix(TRANS, Vect(0, 0, moveSpeed)) * TankRotTrans;
		break;
	case AZUL_KEY::KEY_S:
		TankPrevPos = TankRotTrans;
		TankRotTrans = Matrix(TRANS, Vect(0, 0, -moveSpeed)) * TankRotTrans;
		break;
	case AZUL_KEY::KEY_A:
		TankPrevPos = TankRotTrans;
		TankRotTrans = Matrix(ROT_Y, ShipRotAng) * TankRotTrans;
		break;
	case AZUL_KEY::KEY_D:
		TankPrevPos = TankRotTrans;
		TankRotTrans = Matrix(ROT_Y, -ShipRotAng) * TankRotTrans;
		break;
	case AZUL_KEY::KEY_F:
		Fire();
		break;
	}
}

void Tank::Fire()
{
	bPool->getBullet(TankRotTrans);
	pBulletSound->Play();
}

void Tank::Collision(Cube*)
{
	TankRotTrans = TankPrevPos;
	Matrix world = TankScale * TankRotTrans;
	pGObj_Tank->SetWorld(world);
	UpdateCollisionData(pGObj_Tank->getWorld());
}

void Tank::Collision(IceBlock*)
{
	TankRotTrans = TankPrevPos;
	Matrix world = TankScale * TankRotTrans;
	pGObj_Tank->SetWorld(world);
	UpdateCollisionData(pGObj_Tank->getWorld());
}

void Tank::Collision(SkullEnemy*)
{
	hudPtr->subtractHealth();
	if (hudPtr->isHealthZero())
	{
		LoadGameOverScreen();
	}
}

void Tank::Collision(DogEnemy*)
{
	hudPtr->subtractHealth();
	if (hudPtr->isHealthZero())
	{
		LoadGameOverScreen();
	}
}

void Tank::Update()
{
	Matrix world = TankScale * TankRotTrans;
	pGObj_Tank->SetWorld(world);
	UpdateCollisionData(pGObj_Tank->getWorld());
	UpdateCamera(SceneManager::getCurrScene()->getCamManager()->getCam());
	//Visualizer::ShowCollisionVolume(getCollVolume(), Colors::Green);
	//AudioManager::SetListenerLocation(TankRotTrans);
	Vect pos = TankRotTrans.get(ROW_3);
	//pTerr->ShowCellBelow(pos);
	//pTerr->ShowCellsBelow(getBSphere());
	//pTerr->Intersect(this);
	//pTerr->getTerrainPos(pos);
}

void Tank::Collision(Diamond*)
{
	hudPtr->updateScore(10);
}

void Tank::Collision(Crusher*)
{
	hudPtr->gameOverScreen();
}

void Tank::Collision(Bullet*)
{
	hudPtr->subtractHealth();
	if (hudPtr->isHealthZero())
	{
		LoadGameOverScreen();
	}
}

void Tank::Collision(FirePowerUp*)
{
	bPool->setType(Bullet::BULLET_TYPE::FIRE);
}

void Tank::Collision(ElectricPowerUp*)
{
	bPool->setType(Bullet::BULLET_TYPE::ELECTRIC);
}

void Tank::Collision(GrassTerrain*)
{
	currStatus = SLOWED;
}

void Tank::Collision(NormalTerrain*)
{
	currStatus = NORMAL;
}

void Tank::Collision(IceTerrain*)
{
	currStatus = SPEEDY;
}

void Tank::Collision(LavaTerrain*)
{
	if (!hudPtr->isHealthZero())
	{
		hudPtr->subtractHealth();
		if (hudPtr->isHealthZero())
		{
			hudPtr->gameOverScreen();
		}
	}
}

void Tank::LoadGameOverScreen()
{
	pBulletSound->Stop();
	SceneManager::SetNextScene(new EndScreen());
}

void Tank::UpdateCamera(Camera* pCam3D)
{
	// Placing the camera relative to the tank
	//const Vect CamShipOffset(0, 70, -150);
	//const Vect CamLookAt(0, 0, 0);
	//Vect vNewLookAt = CamLookAt * TankRotTrans;		 // This moves the look-at point relative to tank's position and rotation
	//Vect vNewCamPos = CamShipOffset * TankRotTrans;  // This moves the cam position relative to tank's position and rotation
	//pCam3D->setOrientAndPosition(Vect(0, 1, 0), vNewLookAt, vNewCamPos);
	//pCam3D->updateCamera();

	// Placing the camera CLOSE to the tank
	//const Vect CamShipOffset(0, 30, -70);
	//const Vect CamLookAt(0, 0, 0);
	//Vect vNewLookAt = CamLookAt * TankRotTrans;		 // This moves the look-at point relative to tank's position and rotation
	//Vect vNewCamPos = CamShipOffset * TankRotTrans;  // This moves the cam position relative to tank's position and rotation
	//pCam3D->setOrientAndPosition(Vect(0, 1, 0), vNewLookAt, vNewCamPos);
	//pCam3D->updateCamera();

	// Placing the camera SUPER CLOSE to the tank
	const Vect CamShipOffset(0, 20, -50);
	const Vect CamLookAt(0, 0, 0);
	Vect vNewLookAt = CamLookAt * TankRotTrans;		 // This moves the look-at point relative to tank's position and rotation
	Vect vNewCamPos = CamShipOffset * TankRotTrans;  // This moves the cam position relative to tank's position and rotation
	pCam3D->setOrientAndPosition(Vect(0, 1, 0), vNewLookAt, vNewCamPos);
	pCam3D->updateCamera();

	//Placing the camera INSIDE the tank
	//Vect tankPos = TankRotTrans.get(ROW_3);
	//Vect up(0, 1, 0);
	//Vect forward = tankPos + Vect(0, 0, 1);
	//pCam3D->setOrientAndPosition(up, forward, tankPos);
	//pCam3D->updateCamera();
}

