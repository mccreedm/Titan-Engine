/// <summary>
/// \brief This document explains how to create a demo within the restrictions of this engine, including how to set up user derived classes, standard #includes, and various systems available to the user.
/// \ingroup DOCUMENTATION
/// 
/// \par User Derived Classes:
/// 
/// User derived classes can be set up by simply marking a class as inheriting from one of the engine's base classes. The following example shows how 
/// to create a custom scene that inherits from the Scene base class.
/// 
///
///		#ifndef _DemoGame
///		#define _DemoGame
/// 
///		#include "../../TitanEngine Files/Scene/Scene.h"
/// 
///		class SceneDemo : public Scene
///		{
///		public:
///			DemoGame() = default;
///			DemoGame(const DemoGame&) = delete; //none for now
///			DemoGame& operator=(const DemoGame&) = delete;
///			~DemoGame() = default;
///		private:
///			Tank* pTank = nullptr;
///			BattleFloor* pFloor = nullptr;
///			Cube* pC1 = nullptr;
///			Cube* pC2 = nullptr;
///			Cube* pC3 = nullptr;
///			UFO* pUFO = nullptr;
///			HUD* tempHUD = nullptr;
///			virtual void Initialize();
///			virtual void SceneEnd();
///		};
///			
///		#endif _DemoGame
///		
/// 
/// \par Standard #includes:
///	 
/// What constitutes a standard #include varies greatly depending on the scene. For classes that derive from others, including the base class is optimal.
/// Other examples of standard includes are asset managers - if your class requires a model, a texture, or a shader, including the respective managers
/// will allow you to access the functionality of said classes. Including Scene and SceneManager offers the functionality of Scenes. Other includes might
/// include standard functions like Vectors and Matrices.
/// 
/// \par GameObjects
/// 
/// GameObjects are the cornerstone of a scene, and creating them is simple. Just make a class and have it inherit from GameObject:
/// 
///		class SampleObject : public GameObject
///		{
///		public:
///			SampleObject();
///			SampleObject(const SampleObject&) = delete; //none for now
///			SampleObject& operator=(const SampleObject&) = delete;
///			~SampleObject();
///		
///			virtual void Update();
///			virtual void Draw();
/// 
///			virtual void SceneEntry();
///			virtual void SceneExit();
///		
///			void Collision(Player*);
///		
///		private:
///			GraphicsObject_TextureFlat* pGObj;
///			Matrix SampleObjectScale;
///			Matrix SampleObjectRotTrans;
///		};
/// 
/// In the above class, there are some available functions that are important to know about:
/// The constructor (SampleObject()) is called upon creation of the object and can do many things dependent on what you need - for example, in this case, it could create a new GraphicsObject and assign it to the pGObj pointer to make the object appear in the Scene.
/// The destructor(~SampleObject()) is called either in the Scene destructor or by the user at some time, to remove the object from the scene and clean up memory associated with it, like the GraphicsObject.
/// The Update and Draw functions are facets of GameObjects (which, in this engine, are Updatable and Drawable by default). 
/// Update is called automatically by the Updatable Manager every frame, and performs whatever is in it at that time.
/// Draw is called by the DrawManager at the start of the scene or upon request, making objects appear.
/// 
/// 
/// 
/// \par Available Systems:
/// 
/// Many systems are available within TitanEngine for use by the user. The following are some of the most useful - while they should NOT be directly edited, they offer many functions to help in the creation of games.
/// 
/// TimeManager offers control over in-game time, with functions like FreezeTime offering even greater control.
/// 
/// AlarmManager exists within the same vain, offering the ability to time in-game events to fit the needs of the user.
/// 
/// InputManager offers the ability to use and customize keyboard events to fit the needs of the user.
/// 
/// CollisionManager is the engine's collision system, offering the user the ability to implement and customize collision of different GameObjects.
/// 
/// Visualizer exists to display the hitboxes of GameObjects, making collision easier to test.
/// 
/// ShaderManager allows the user to load and use custom shaders, as well as offering default shaders.
/// 
/// ModelManager allows the user to load and use custom models, as well as offering default models.
/// 
/// TextureManager allows the user to load and use custom textures, as well as offering default textures.
/// 
/// ImageManager allows the user to load and use custom images, as well as offering default images.
/// 
/// 
/// \par For Other Info:
/// 
/// See details on specific systems in their specified document. For example, for info on Scene, go to "SceneTutorial".
/// 
/// </summary>
class DemoDocumentation {};
