/// <summary>
/// \brief This document details the updatable and drawable qualities of GameObjects, including how to mark objects for update / draw and useful tips.
/// \ingroup DOCUMENTATION
/// 
/// \par Update Registration / Draw Registration
/// 
///	In order for the engine to automatically update and draw user objects, the user must mark them as such so it knows!
/// This can be done by calling the SubmitDrawRegistration()/SubmitUpdateRegistration() and SubmitDrawDeregistration()/SubmitUpdateDeregistration() functions.
/// The following snippet demonstrates how to use these:
/// 
///		Cube::Cube()
///		{
///			*construction code here*
///			SubmitEntry();
///		}
///		
///		void Cube::SceneEntry()
///		{
///			SubmitUpdateRegistration();
///			SubmitDrawRegistration();
///		}
/// 
///		Cube::~Cube()
///		{
///			SubmitExit();
///			*destruction code here*
///		}
/// 
///		void Cube::SceneExit()
///		{
///			SubmitUpdateDeregistration();
///			SubmitDrawDeregistration();
///		}
/// 
/// In this example, the custom SceneEntry and SceneExit functions (see GameObject Tutorial for more information on those) register and deregister the Cube
/// for drawing and updating. Always call the Submit____Registration() functions - these are the user access functions that tell the engine to call the actual
/// Draw/Update registration functions!
/// 
/// \par Update / Draw Tips
/// 
/// It's advisable to always put the Update/Draw registration near each other and other registrations. It might be a good idea to make separate RegisterAll() and
/// DeregisterAll() functions that handle all of it in one block for ease of access!
/// 
/// </summary>
class UpdatableDrawableTutorial {};

