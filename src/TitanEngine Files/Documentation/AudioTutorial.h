
/// <summary>
/// \brief This document details the audio system, including audio types, how to upload sound effects and music, how to play and stop audio, spatialization, looping, and pitch/volume control.
/// \ingroup DOCUMENTATION
/// 
/// \par Audio Types
/// 
/// There are two Audio types in the current iteration of Titan Engine: Sound Effects and Music.
/// 
/// Music is more suited to longform audio, and loops by default. Its spatialization is disabled by default.
/// 
/// Sound Effects are more suited to shortform audio, and do not loop. The spatialization of Sound Effects is enabled by default.
/// 
/// Both of these audio types can benefit from the methods included in the Audio base class - their separate existence is for ease of use.
/// 
/// Choose whichever benefits the situation!
/// 
/// \par Audio Loading
/// 
/// The Audio Manager has simple functions that allow you to upload music and sound effects and 'map' them to a key whose name is your choice.
/// 
/// The following example demonstrates how to upload Music and Sound effects:
/// 
///		AudioManager::LoadSFX("BulletSound", "bullet.wav");
///		AudioManager::LoadMusic("BackgroundMusic", "backgroundmusic.wav");
/// 
///	In order to access these methods, all you have to do is #include the respective manager in your class, and their methods will become available!
/// You also must place all custom sounds and music into their respective folders in the Assets/Audio/ folder.
/// For ease of access, the LoadResources file acts as the current hub for uploaded content.
/// 
/// \par Assigning Audio
/// 
///	Now that you've uploaded your custom audio, you can use it by referencing the key that you named yourself. For example, in the Cube object class:
///	
/// 	class Cube
///		{
///			...
///			private:
///			SoundEffect* cubeSound;
///			Music* cubeMusic;
///		}
///		Cube::Cube()
///		{
///				cubeSound = AudioManager::GetSoundEffect("Noise1");
///				cubeMusic = AudioManager::GetMusic("Song1");
///		}
/// 
/// \par Playing Audio
/// 
/// To play Audio, simply call the Play() function, which is shared by both SoundEffect and Music.
/// 
///		cubeSound->Play();
/// 
/// It's as simple as that!
/// 
/// \par Stopping Audio
/// 
///	All Audio will automatically stop on Scene shutdown, but if you want to stop it before then, you can call the Stop() function, shared by both SoundEffect and Music.
/// 
///		cubeSound->Stop();
/// 
/// \par Pitch and Volume Adjustment
/// 
/// If you want to adjust the Volume or Pitch of the SoundEffect or Music you're working with, it's simple!
/// All you have to do is call the ChangeVolume(float volume) or ChangePitch(float pitch) functions.
/// Higher floats correspond with higher volume/pitch.
/// 
///		cubeSound->ChangePitch(5.0f);
///		cubeSound->ChangeVolume(0.5f);
/// 
/// \par Looping
/// 
/// If you want a SoundEffect or Music to loop within your scene, that's easy to do too!
/// To mark Audio as looping, simply call the LoopingOn function:
/// 
///		cubeSound->LoopingOn();
/// 
/// To mark Audio as not looping, call the LoopingOff function:
/// 
///		cubeSound->LoopingOff();
/// 
/// There is also an ease of access function to check if the audio is looping:
/// 
///		cubeSound->checkIsLooping();
/// 
/// The above function returns true if the audio is looping and false if it is not.
/// 
/// \par Fading In / Out
/// Fade In / Out is also supported. 
///	To fade in, you can set the fade in time and it will automatically be applied by the engine:
/// 
///		cubeSound->SetFadeInTime(1.5f);
/// 
/// Fading Out is slightly more complex. To fade out, call the StartFadeOut(float time) function:
/// 
///		cubeSound->StartFadeOut(1.5f);
/// 
/// Fading out does not happen automatically - it will have to be called by the user.
/// 
/// \par Spatialization
/// 
/// 3D Spatialization is supported by the engine, and its setup is fairly easy!
/// 
/// To set an audio as spatialized, simply call the EnableSpatialization() function:
///	
///		cubeSound->EnableSpatialization();
/// 
/// On the contrary, to disable it, simply call the DisableSpatialization() function:
/// 
///		cubeSound->DisableSpatialization();
/// 
/// By default, the engine will have the "listener" be the Camera. If you would like to place the listener at a different location, this is possible through the SetListenerLocation function.
/// There are two versions of the GetListenerLocation function; one takes a Matrix, and the other three separate Vectors for Position, Direction, and Up.
/// Both are mostly identical in functionality, with the former doing the annoying work of getting location data from the Matrix for you.
/// The following example shows how to call this function, starting with the Matrix form:
/// 
///		AudioManager::SetListenerLocation(CubeRotTrans);
///
/// Here is a demonstration of the format of the Vector form:
/// 
///		AudioManager::SetListenerLocation(CubePosVect, CubeDirVect, CubeUpVect);
/// 
/// If you set a custom listener location, make sure to update it in the Update function of the listener.
/// 
///	To adjust the Sound Position, Direction, Velocity, and Doppler Strength (all of which impact the strength of the spatialization effect), simply call the following functions:
/// 
/// 	cubeSound->SetSoundPosition(CubeRotTrans.get(ROW_3));
///		cubeSound->SetSoundVelocity(Vect(50.0f, 0.0f, 0.0f));
///		cubeSound->SetSoundDirection(Vect(50.0f, 0.0f, 0.0f));
///		cubeSound->SetSoundDoppler(10.0f);
/// 
/// The above example sets the Sound Position to the Cube's location, sets the velocity to move quickly on the X axis, sets the sound direction to the X axis, and sets the doppler strength to 10.0f.
/// These options can help to customize the spatialization effect to your liking, but they are not required to be set to hear it - customize them to your liking!
/// 
/// For a basic demonstration of spatialization, please see the AudioDemoScene.
/// 
/// </summary>
class AudioTutorial {};

