//Audio
//MM 2026
#include "Audio.h"
#include "AudioManager.h"
#include "AudioAttorney.h"
#include "../Scene/Scene.h"

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Creates the audio using the filename and audio type. Audio type will determine the path of the audio. Fails if audio type is invalid or if audio cannot be found.
/// </summary>
/// <param name="audioFileName"></param>
/// <param name="aType"></param>
Audio::Audio(const std::string& audioFileName, AUDIO_TYPE aType)
{
	ma_result result;
	audioPath = audioFileName;
	std::string completePath;
	
	switch (aType)
	{
	case AUDIO_TYPE::Music:
		completePath = audioPath;
		break;
	case AUDIO_TYPE::SoundEffect:
		completePath = audioPath;
		break;
	default:
		DebugMsg::out("Invalid Audio Type Specified\n");
		return;
	}
	
	result = ma_sound_init_from_file(&AudioAttorney::EngineRetrieval::GetEngine(), completePath.c_str(), 0, nullptr, nullptr, &pSound);
	if (result != MA_SUCCESS)
	{
		DebugMsg::out("Failed to create Audio Object\n");
	}
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Plays audio with consideration for fade-in time. Fade-In time only used on looping, if >0.
/// </summary>
void Audio::Play()
{
	if (isLooping && fadeInTime > 0)
	{
		ma_sound_set_fade_in_milliseconds(&pSound, 0.0f, volume, static_cast<ma_uint64>(fadeInTime));
	}
	ma_sound_start(&pSound);
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Stops the audio. Only used in cases of looping audio - non-looping audio will automatically stop when it reaches its end.
/// </summary>
void Audio::Stop()
{
	ma_sound_stop(&pSound);
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Uninitializes the sound. Called by the AudioManager - user should not directly call this. Will fail if called by the user.
/// </summary>
void Audio::Uninit()
{
	ma_sound_uninit(&pSound);
	pSound = {}; //basically nullptr(?)
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Adjusts the pitch to the desired value specified by the user. Higher pitch value corresponds with higher pitch.
/// </summary>
/// <param name="_pitch"></param>
void Audio::ChangePitch(float _pitch)
{
	pitch = _pitch;
	ma_sound_set_pitch(&pSound, pitch);
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Adjusts the volume to the desired value specified by the user. Higher volume value corresponds with higher volume.
/// </summary>
/// <param name="_volume"></param>
void Audio::ChangeVolume(float _volume)
{
	volume = _volume;
	ma_sound_set_volume(&pSound, volume);
}

/// <summary>
/// SPATIALIZATION SECTION
/// </summary>

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Enables spatialization.
/// </summary>
void Audio::EnableSpatialization()
{
	ma_sound_set_spatialization_enabled(&pSound, true);
	ma_sound_set_pinned_listener_index(&pSound, 0);
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Disables spatialization.
/// </summary>
void Audio::DisableSpatialization()
{
	ma_sound_set_spatialization_enabled(&pSound, false);
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Sets the sound position, which impacts where the user hears the sound from if spatialization is enabled.
/// </summary>
/// <param name="_pos"></param>
void Audio::SetSoundPosition(const Vect& _pos)
{
	ma_sound_set_position(&pSound, _pos.X(), _pos.Y(), _pos.Z());
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Sets the direction of the sound, which impacts the strength of the doppler effect based on the position of the listener.
/// </summary>
/// <param name="_dir"></param>
void Audio::SetSoundDirection(const Vect& _dir)
{
	ma_sound_set_direction(&pSound, _dir.X(), _dir.Y(), _dir.Z());
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Sets the sound velocity, which impacts the strength of the doppler effect.
/// </summary>
/// <param name="_vel"></param>
void Audio::SetSoundVelocity(const Vect& _vel)
{
	ma_sound_set_velocity(&pSound, _vel.X(), _vel.Y(), _vel.Z());
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Sets the doppler effect, with the user specifying the strength of the effect.
/// Higher doppler value = stronger and more noticeable effects to pitch.
/// </summary>
/// <param name="dFactor"></param>
void Audio::SetSoundDoppler(float dFactor)
{
	ma_sound_set_doppler_factor(&pSound, dFactor);
}

/// <summary>
/// LOOPING SECTION
/// </summary>

/// <summary>
/// /brief Starts Audio fadeout.
/// \ingroup Audio AudioManager SoundEffect Music
/// 
/// This function starts the Audio fadeout, with the user specifying the time it should take to fade.
/// </summary>
/// <param name="time"></param>
void Audio::startFadeOut(float time)
{
	//according to manual: current time can be used as volumeBegin parameter with -1
	ma_sound_set_fade_in_milliseconds(&pSound, -1, 0.0f, static_cast<ma_uint64>(time));
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Sets the fade in time of the Audio to the specified float.
/// </summary>
/// <param name="time"></param>
void Audio::setFadeInTime(float time)
{
	fadeInTime = time;
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Toggles looping on.
/// </summary>
void Audio::LoopingOn()
{
	isLooping = true;
	ma_sound_set_looping(&pSound, MA_TRUE);
}

/// <summary>
/// \ingroup Audio AudioManager SoundEffect Music
/// Toggles looping off.
/// </summary>
void Audio::LoopingOff()
{
	isLooping = false;
	ma_sound_set_looping(&pSound, MA_FALSE);
}
