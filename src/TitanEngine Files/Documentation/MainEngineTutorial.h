/// <summary>
/// \brief This document details the main engine class.
/// \ingroup DOCUMENTATION
/// 
/// \par Main Engine
/// 
/// The Main Engine class contains several integral methods that make the Titan Engine function.
/// 
/// The main engine .cpp file must ****NOT**** be touched by the user, but there are several other functions in other separate
/// files that can be modified by the user.
/// 
/// \par GameInitialize.cpp
/// 
/// GameInitialize currently contains function calls that can be customized by the user:
/// 
/// - setWindowName("TitanEngine") can be modified to the user's game name.
/// - setClearColor can be modified to change the background color.
///	- the getWindowRect / setWidthHeight section can be changed to hard code window size rather than adapting to screen size.
/// 
/// \par GameEnd.cpp
/// 
/// GameEnd is empty by default, but can be modified to include any ending protocol that the user sees fit.
/// 
/// 
/// \par LoadAllResources.cpp
/// 
/// LoadAllResources, located within the "Resources" filter, is the file where all of the calls to asset managers to upload content are collected. This file
/// can be modified to include or exclude whatever content the user deems necessary, making it easily to locate and upload resources.
/// 
class MainEngineTutorial {};

