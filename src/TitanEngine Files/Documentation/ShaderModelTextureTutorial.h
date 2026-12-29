/// <summary>
/// \brief This document details the shader, model and texture systems, including how to upload textures, models, and shaders, how to retrieve them using keys, and
/// how to access defaults.
/// 
/// \par Uploading Custom Content
/// 
///	The Model, Shader, and Texture Managers all have functions that allow you to upload custom content and 'map' it to a key whose name is your choice.
/// 
/// The following example demonstrates how to upload a custom shader, texture, and model:
/// 
///		ModelManager::loadModel("pModelSpaceFrigate", "space_frigate.azul");
/// 	ShaderManager::loadShaders("pShaderObject_colorNoTexture", "colorNoTextureRender");
///		TextureManager::loadTexture("pTextPlane", "grid.tga");
/// 
/// In order to access these methods, all you have to do is #include the respective manager in your class, and their methods will become available!
/// The leftmost parameter in these functions is the key - it can be named whatever you would like. Make it something memorable.
/// The rightmost parameter is the file name. In the Assets folder of the Titan Engine, place the file within the respective folder (Models, for example),
/// and then write the name of the file as the rightmost parameter, INCLUDING the file extension. Each manager has a default file path, so you needn't worry about
/// writing out the entire path.
/// 
/// The Model Manager in particular is also a bit special. It has several methods of uploading models - the above is the first, taking a custom model in the form of an
/// Azul file. However, if you are in need of something simple such as a cube or a plane, the Model Manager has functionality that helps make that easy.
/// 
/// To create a cube or another premade model using the Model Manager, simply replace the filename in loadModel with the following:
/// 
///		ModelManager::loadModel("pModelSphere", Model::PreMadeModels::UnitSphere);
/// 
/// The Model class offers many prebuilt models, so if you're in need of something simple, it's unneccesary to search the Internet for one.
/// The ModelManager can also create a plane if you specify the area and UV values, like so:
/// 
///		ModelManager::loadModel("pModelPlane", 400, 2, 2);
/// 
/// Both of these aspects can help you in making things such as your game's playing field - easily and quickly.
/// 
/// For ease of access, the LoadResources file acts as a current hub for uploaded content.
/// You also must place all custom shaders, textures, and models into their respective folders in the Assets/ folder.
/// 
/// \par Using Custom Content
/// 
///	Now that you've uploaded your custom content, you can use it by referencing the key that you named yourself. For example, in the .cpp file of the Cube object class:
/// 
///		Cube::Cube()
///		{
///			pGObj_Cube = new GraphicsObject_TextureFlat(ModelManager::getDefCube(), ShaderManager::getShaderObj("pShaderObject_texture"), TextureManager::getTexture("pCubeText"));
///		}
/// 
/// In the above snippet, I create a cube object with a special model function (detailed in the 'Defaults' section below), as well as my custom shader and texture.
/// 
/// \par Defaults
/// 
/// Titan Engine comes preloaded with several default options for models, textures, and shaders. To retrieve one of these, the managers have special functions, like so:
/// 
///		ModelManager::getDefCube();
/// 
/// This function retrieves the preloaded default cube model.
/// 
///		ShaderManager::getDefSpriteShader();
/// 
/// This function retrieves the default shader for sprites (see Sprite Tutorial for more information).
/// 
///		TextureManager::getDefSpriteTexture();
/// 
/// This function retrieves the default texture for sprites (see Sprite Tutorial for more information).
/// </summary>
class ShaderModelTextureTutorial {};

