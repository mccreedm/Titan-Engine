/// <summary>
/// \brief This document details the keyboard system, including how to detect inputs from the player and functionality that could stem from that.
/// 
/// \par Input Detection
/// 
///	To detect input from the player, all you have to do is 'arm' a specific key like so:
/// 
/// 
///		void Tank::SceneEntry()
///		{
///			SubmitDrawRegistration();
///			SubmitUpdateRegistration();
///		
///			SubmitKeyRegistration(AZUL_KEY::KEY_W, KeyEvents::KEY_PRESS);
///			SubmitKeyRegistration(AZUL_KEY::KEY_S, KeyEvents::KEY_PRESS);
///			SubmitKeyRegistration(AZUL_KEY::KEY_A, KeyEvents::KEY_PRESS);
///			SubmitKeyRegistration(AZUL_KEY::KEY_D, KeyEvents::KEY_PRESS);
///			SubmitKeyRegistration(AZUL_KEY::KEY_F, KeyEvents::KEY_PRESS);
///			SetCollidableGroup<Tank>();
///			SubmitCollisionRegistration();
///		}	
///		
///	In this example, the keys WASDF are all registered as Key Press events. To deregister, it's very similar:
/// 
///		void Tank::SceneExit()
///		{
///			SubmitDrawDeregistration();
///			SubmitUpdateDeregistration();
///			SubmitKeyDeregistration(AZUL_KEY::KEY_W, KeyEvents::KEY_PRESS);
///			SubmitKeyDeregistration(AZUL_KEY::KEY_S, KeyEvents::KEY_PRESS);
///			SubmitKeyDeregistration(AZUL_KEY::KEY_A, KeyEvents::KEY_PRESS);
///			SubmitKeyDeregistration(AZUL_KEY::KEY_D, KeyEvents::KEY_PRESS);
///			SubmitKeyDeregistration(AZUL_KEY::KEY_F, KeyEvents::KEY_PRESS);
///			SubmitCollisionDeregistration();
///		
///			//to switch scene
///			SubmitKeyDeregistration(AZUL_KEY::KEY_U, KeyEvents::KEY_PRESS);
///		}
/// 
/// In order to actually assign functionality to these keys now that they're detected, we can override the KeyPressed function like so:
/// 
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
///			case AZUL_KEY::KEY_F:
///				Fire();
///				break;
///			}
///		}
/// 
/// In this example, we use a switch statement to assign movement functionality to WASD, with F being assigned to fire a bullet.
/// 
/// \par Multiple Registration
/// 
/// If you want to assign multiple objects to do something for the same key, feel free! Titan Engine's input system allows for mutiple objects to have functionality
/// with the same key. Use this to your advantage - maybe an enemy type will fire when the player does, which can be coded by registering the F key on both.
/// 
/// </summary>
class InputKeyboardTutorial {};

