/// <summary>
/// \brief This document details the Visualizer tool, used for visualizing collision within Titan Engine.
/// \ingroup DOCUMENTATION
/// 
/// \par Using the Visualizer
/// 
/// To use the Visualizer, make sure to include both Visualizer.h and Colors.h (see the Colors tutorial for more information on the Colors class)
/// Then, in the GameObject's Update function, simply call the Visualizer class' ShowCollisionVolume function as follows:
/// 
/// 	Visualizer::ShowCollisionVolume(getCollVolume(), Colors::Green);
/// 
/// The hitbox visualized varies based on what collision volume is assigned to the object.
/// The function, however, is universal - no matter what volume it is set to, the function will work the same.
/// See the Collision tutorial for the different Collision Volume options. 
/// 
/// To change the color, simply choose from those preloaded into the Colors class as the second parameter, or modify said class to include a custom color.
/// 
/// </summary>
class VisualizerTutorial {};

