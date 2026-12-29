#pragma once

#ifndef _RegistrationState
#define _RegistrationState

//putting this is its own class since Alarmable, Updatablem, AND Drawable all use it.
enum class RegistrationState
{
	CURRENTLY_REGISTERED,
	CURRENTLY_DEREGISTERED,

	PENDING_REGISTRATION,
	PENDING_DEREGISTRATION
};

#endif _RegistrationState
