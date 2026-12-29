/// <summary>
/// \brief This document details the alarmable system, including how to arm an alarm, alarm registration/deregistration, alarm loops, and alarm functions.
/// 
/// \par Arming and Rearming an Alarm
/// 
///	To arm an alarm, simply call the SubmitAlarmRegistration function while specifying the alarm that you want to arm.
/// The following snippet demonstrates how to arm an alarm:
/// 
/// 
///	Cube::Cube()
///	{
///		pGObj_Cube = new GraphicsObject_TextureFlat(ModelManager::getDefCube(), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pCubeText"));
///		CubeRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, 10.0f, 0);
///		Matrix tmp = CubeScale * CubeRotTrans;
///		pGObj_Cube->SetWorld(tmp);
///	
///		SubmitEntry();
///		SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 2.5f);
///	}
/// 
/// In this constructor, after initializing the basics of the cube, we submit the alarm registration with the parameters of the alarm we want armed
/// as well as the time we want it armed for as a float. In this case, we register Alarm0 and arm it to go off in 2.5 seconds.
/// 
/// After an alarm goes off, it will automatically deregister itself. However, if you wish, you can instantly rearm it like this:
/// 
///		void Cube::Alarm0()
///		{
///			DebugMsg::out("Alarm 0 Triggered\n");
///			SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 2.5f);
///		}
/// 
/// In this example Alarm0 function, we simply print a message to the Debug output showing that the alarm has worked while rearming it for 2.5 seconds once again.
/// 
/// \par Alarm Loops
/// 
/// Alarms can create loops using Titan Engine by arming one another. The following example shows two alarms registering each other in a loop:
/// 
///		void Cube::Alarm0()
///		{
///			DebugMsg::out("Alarm 0 Triggered\n");
///			SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM2, 3.0f);
///		}
///		
///		void Cube::Alarm2()
///		{
///			DebugMsg::out("Alarm 2 Triggered\n");
///			SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM0, 3.0f);
///		}
/// 
/// \par Alarm Functions
/// 
/// The AlarmManager offers many unique functions to help the user with timing.
/// The addTime function can be used to add time to a specific alarm, perhaps by another object. For example:
/// 
///		void Cube::Alarm0()
///		{
///			DebugMsg::out("Alarm 0 Triggered\n");
///			SubmitAlarmRegistration(AlarmableManager::AlarmNo::ALARM2, 3.0f);
///			AlarmableManager::
///		}
/// 
/// </summary>
class AlarmTutorial {};

