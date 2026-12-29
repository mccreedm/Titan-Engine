/// <summary>
/// \brief This document details the GameObject life cycle, including how to mark an object for entry/exit.
/// \ingroup DOCUMENTATION
/// 
/// \par Object Entry and Exit
/// 
/// When an object enters a scene, it's imperative that you mark it to do so as follows:
/// 
///		Cube::Cube()
///		{
///			pGObj_Cube = new GraphicsObject_TextureFlat(ModelManager::getDefCube(), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pCubeText"));
///		
///			setScale(10.0f, 10.0f, 10.0f);
///			CubeRotTrans = Matrix(ROT_Y, 0) * Matrix(TRANS, 0, 10.0f, 0);
///			Matrix tmp = CubeScale * CubeRotTrans;
///			pGObj_Cube->SetWorld(tmp);
///		
///			SubmitEntry();
///		}
/// 
/// Once entry is submit, you can make your own custom SceneEntry function that includes all the necessary registration (further detailed in UpdatableDrawableTutorial):
/// 
///		void Cube::SceneEntry()
///		{
///			SubmitUpdateRegistration();
///			SubmitDrawRegistration();
///			**possibly Collision/Input Registration too!**
///		}
/// 
/// The same goes for SubmitExit, except this time around, in the object's destructor:
/// 
///		Cube::~Cube()
///		{
///			SubmitExit();
///			delete pGObj_Cube;
///		}
/// 
///		Cube::SubmitExit()
///		{
///			SubmitUpdateDeregistration();
///			SubmitDrawDeregistration();
///			**possibly Collision/Input Deregistration too!**
///		}
/// 
/// </summary>
class GOLifeCycleTutorial {};

