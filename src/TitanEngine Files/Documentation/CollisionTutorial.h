/// <summary>
/// \brief This document details the Collision system within Titan Engine, including how to register tests, collision pairings, collision functions, and
/// collision registration / deregistration.
/// \ingroup DOCUMENTATION
/// 
/// \par Registering / Deregistering Objects for Collision
/// 
/// To register an object for Collision, you must do so in either their constructor or the SceneEntry() function of your creation:
/// 
///		void Cube::SceneEntry()
///		{
///			SubmitUpdateRegistration();
///			SubmitDrawRegistration();
/// 
/// 		SetCollidableGroup<Cube>();
///			SubmitCollisionRegistration();
/// 
///			setColliderModel(pGObj_Cube->getModel(), VOLUME_TYPE::BSPHERE);
///			UpdateCollisionData(pGObj_Cube->getWorld());
///		}
/// 
/// First and foremost, you must set the GameObject's Collidable group. In this case, I set it as Cube because that is the class we are in.
/// Then, you must do the usual registration request.
/// 
/// After you do that, you must take the model of the GameObject you are working with and set the Collider Model.
/// In this same command, you must specify the volume type. See more info on volume types in the Volume Types section below.
/// Finally, to finish registering the object for Collision, you must call UpdateCollisionData with the object's world matrix.
/// 
/// Every time the object changes position, you MUST update the collision data:
/// 
///		void Tank::Update()
///		{
///			Matrix world = TankScale * TankRotTrans;
///			pGObj_Tank->SetWorld(world);
///			UpdateCollisionData(pGObj_Tank->getWorld());
///		}
/// 
/// Deregistering an object is much simpler. All you must do is the usual deregistration command:
/// 
///		void Tank::SceneExit()
///		{
///			SubmitCollisionDeregistration();
///		}
/// 
/// \par Test Registration
/// 
/// Collision will not work without registering Collision tests, whether that be a collision pairing or a collision self test.
/// This must be done in the cpp file of whatever custom Scene you are using:
/// 
///		void DemoGame::Initialize()
///		{
///		
///			***initialization code for the below objects***
/// 
///			SetCollisionPair<Tank, Cube>();
///			SetCollisionPair<Tank, SkullEnemy>();
///			SetCollisionPair<Tank, Diamond>();
///			SetCollisionPair<Bullet, Cube>();
///			SetCollisionSelf<Cube>();
///		}
/// 
/// \par Collision Functions
/// 
///	Now that you have registered the objects for collision, you MUST create collision functions. In the case of a collision pair, each member must have their own function:
/// 
///		void Tank::Collision(Cube*)
///		{
///			DebugMsg::out("Collision: Tank hit Cube");
///		}
/// 
///		void Cube::Collision(Tank*)
///		{
///			DebugMsg::out("Collision: Cube hit Tank");
///		}
/// 
/// In the case of a self collision:
/// 
///		void Tank::Collision(Tank*)
///		{
///			DebugMsg::out("Bonk");
///		}
/// 
/// \par Volume Types
/// 
/// Collision in the current iteration of Titan Engine allows the user to set the volume type to one of three options:
/// 
/// The Bounding Sphere is a basic volume type that creates a circular hitbox around the object. This volume type is the most general.
/// The AABB is a square bounding type that creates an axis-aligned box around the object.
/// The OBB is another square bounding type, with this one not being axis-aligned.
/// 
/// In the above section, information was listed on how to assign a specific volume type to an object. The different volume types can interact with each other using different collision math provided in the engine.
/// In addition, the Visualizer provides different methods to visualize and test each volume type, meaning that the player is free to experiment with whichever might best fit the specific object.
/// 
/// </summary>
class CollisionTutorial {};

