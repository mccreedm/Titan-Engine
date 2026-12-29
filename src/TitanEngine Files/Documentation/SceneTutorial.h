
/// <summary>
/// \brief This document details the useful functions within the scene class, including scene initialization and end, camera functions, and other information. 
/// \ingroup DOCUMENTATION
/// 
/// \par Scene Initialization / End:
/// 
///	Scenes within TitanEngine do not have default initialization / end functions - that is up to the user.
/// Initialization and Scene End functions are very useful for a clean and legible implementation of things like drawable registration.
/// The following example shows what common initialize / end functions may look like.
/// 
///		void DemoGame::Initialize()
///		{
///			pFloor = new BattleFloor();
///			pTank = new Tank();
///		
///			pC1 = new Cube();
///			pC1->setScale(20.0f, 30.0f, 20.0f);
///			pC1->setPos(50.0f, 10.0f, 0.0f);
///		
///			pC2 = new Cube();
///			pC2->setScale(20.0f, 10.0f, 10.0f);
///			pC2->setPos(-50.0f, 10.0f, 0.0f);
///		
///			pC3 = new Cube();
///			pC3->setScale(10.0f, 10.0f, 25.0f);
///			pC3->setPos(-75.0f, 10.0f, 25.0f);
///		
///			pUFO = new UFO();
///			pSkull = new SkullEnemy();
///			pDiamond = new Diamond();
///		
///			//pSkull->setPos(-25.0f, 10.0f, 25.0f);
///			pDiamond->setPos(-25.0f, 5.0f, -25.0f);
///		
///			tempHUD = new HUD();
///		
///			pTank->SetHUD(tempHUD);
///		
///			SetCollisionPair<Tank, Cube>();
///			SetCollisionPair<Tank, SkullEnemy>();
///			SetCollisionPair<Tank, Diamond>();
///			SetCollisionSelf<Cube>();
///		
///		}
///		
///		void DemoGame::SceneEnd()
///		{
///			delete pFloor;
///			delete pTank;
///			delete pUFO;
///			delete pSkull;
///			delete pC1;
///			delete pC2;
///			delete pC3;
///			delete pDiamond;
///			delete tempHUD;
///		}
/// 
/// \par Scene Update / Draw
/// 
/// Scenes in Titan Engine are designed to update and draw automatically, drawing and updating whatever objects have been submitted to them for registration.
/// For more info on registration, see the Updatable / Drawable tutorial.
/// 
///	\par Scene Functions for Users
/// 
/// The Titan Engine contains many functions that you might find to be very helpful in your scenes. 
/// The following is a list of common functions with explanations of what they do, as well as examples of how they are used.
/// 
/// getCurrScene() returns the current Scene to the user, which is useful both to tell what the current scene is and for things like swapping scenes.
/// 
/// In the same vein, changeScene(Scene* newScene) takes a new scene as a parameter and loads another scene. This is useful for things such as level changes.
/// The following is an example of this function's practical application:
/// 
///		void Tank::KeyPressed(AZUL_KEY _k)
///		{
///			switch (_k)
///			{
///			case AZUL_KEY::KEY_W:
///				TankPrevPos = TankRotTrans;
///				TankRotTrans = Matrix(TRANS, Vect(0, 0, ShipTransSpeed)) * TankRotTrans;
///				break;
///			case AZUL_KEY::KEY_S:
///				TankPrevPos = TankRotTrans;
///				TankRotTrans = Matrix(TRANS, Vect(0, 0, -ShipTransSpeed)) * TankRotTrans;
///				break;
///			case AZUL_KEY::KEY_A:
///				TankPrevPos = TankRotTrans;
///				TankRotTrans = Matrix(ROT_Y, ShipRotAng) * TankRotTrans;
///				break;
///			case AZUL_KEY::KEY_D:
///				TankPrevPos = TankRotTrans;
///				TankRotTrans = Matrix(ROT_Y, -ShipRotAng) * TankRotTrans;
///				break;
///			case AZUL_KEY::KEY_U:
///				SceneManager::SetNextScene(new SwapScene);
///				break;
///			case AZUL_KEY::KEY_F:
///				Bullet* b = bPool->getBullet();
///				Matrix world = TankRotTrans;
///				b->Initialize(world);
///				break;
///			}
///		}
/// 
/// This code snippet illustrates a scene change being executed by pressing the U key while a Tank object is on screen. 
/// (For more information on input and keyboard management, please see the Input/Keyboard tutorial.)
/// 
/// 
/// SetStartScene(Scene* _s) is used by the programmer ONLY ONCE in the game's initialization to set the first scene.
/// 
/// getCamManager() returns the Scene's personal Camera Manager, and this has many applications; for example, you can use the newly acquired Camera Manager to render an object.
/// The following is an example of this function in use:
/// 
///		void Cube::Draw()
///		{
///			Camera* pCam3D = SceneManager::getCurrScene()->getCamManager()->getCam();
///			pGObj_Cube->Render(pCam3D);
///		}
/// 
/// In this function, the user retrieves the CameraManager and gets the current camera from it. They then render the Cube object using said camera.
/// 
/// </summary>
class SceneTutorial {};

