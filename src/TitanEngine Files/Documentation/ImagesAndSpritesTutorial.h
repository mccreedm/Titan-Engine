/// <summary>
/// \brief This document details the image and sprite functionality of Titan Engine, including uploading custom sprites, rendering, sprite fonts and strings, and useful functions.
/// \ingroup DOCUMENTATION
/// 
/// \par Uploading Images and Sprites
/// 
///	The ImageManager within Titan Engine has the functionality that you need to upload and use custom sprites baked into it.
/// The following example demonstrates how to upload custom images and sprites.
/// 
///		TextureManager::loadTexture("pHeartText", "heart.tga");
///		ImageManager::loadImage("heartSprite", TextureManager::getTexture("pHeartText"));
/// 
/// It is VERY important that you upload the texture first, as the ImageManager's loadImage function takes both a key of your naming and a texture.
/// Once you've loaded the texture, simply retrieve it and load it into the ImageManager.
/// 
/// \par Accessing Custom Content
/// 
/// To access your custom Images and Sprites, simply do as follows:
/// 
/// 	heartSprite = new TitanSprite("heartSprite");
///		heartSprite->setScaleFactor(0.3f, 0.3f);
///		heartSprite->setCenter(cWidth / 2 - 125, cHeight / 2 - 50);
/// 
/// In the above example, I call the custom constructor of the TitanSprite class using the key that I assigned to my custom sprite.
/// I then use several of the functions listed in the "Useful Functions" section below to modify my sprite.
/// 
/// \par Rendering 2D Sprites and Images
/// 
/// 2D Sprites and Images MUST be rendered with the 2D Camera, which can easily be retrieved from the Camera Manager.
/// The following example shows how to retrieve and use the 2D Camera to render a sprite.
/// 
///		void HUD::Draw2D()
///		{
///			Camera* pCam2D = SceneManager::getCurrScene()->getCamManager()->getCam(CameraManager::CamType::CAMERA_2D);
///			heartSprite->Render(pCam2D);
///		}
/// 
/// \par Sprite Fonts
/// 
/// Sprite Fonts are made easy in the Titan Engine - simply upload a Sprite Font using the SpriteFont Manager.
/// The following example showcases how to upload a custom Sprite Font using the file name and a custom key:
/// 
/// 	SpriteFontManager::loadSpriteFont("GameFont", "customFont");
/// 
/// To access your custom spriteFont, simply use the SpriteFont Manager's getSpriteFont function:
/// 
/// 	gameFont = SpriteFontManager::getSpriteFont("GameFont");
/// 
/// \par Sprite Strings
/// 
/// It's also easy to create custom Sprite Strings in Titan Engine. Simply create a new Sprite String with your font, the text, and the positioning like so:
/// 
/// 	myString = new SpriteString(GameFont, "I'm a SpriteString! ", 200, 200);
/// 
/// In the following section, I will also detail several functions available for use by the user that make manipulating and changing Sprite Fonts and Strings easier.
/// 
/// \par Useful Functions
/// 
/// getDefaultFont() loads the engine's default Arial font.
/// 
/// SpriteString's Set(int x, int y) function allows you to keep the same text while changing the position of the string.
/// 
/// SpriteString's Set(SpriteFont* sF, std::string s, int x, int y) function allows you to change both the text and the string.
/// IMPORTANT: Make sure to call Render() again after doing this so the change is reflected!
/// 
/// The TitanSprite class also features the setScaleFactor(float x, float y) function to change the scale factor of the sprite:
/// 
///		heartSprite1->setScaleFactor(0.3f, 0.3f);
/// 
/// As well as the setCenter function to change the sprite's center:
/// 
///		heartSprite1->setCenter(cWidth / 2 - 50, cHeight / 2 - 50);
/// 
/// If you want to change the scale by absolute pixel size rather than factor, that is possible as follows:
/// 
///		heartSprite1->setScalePixel(400.0f, 400.0f);
/// 
/// 
class ImagesAndSpritesTutorial {};

