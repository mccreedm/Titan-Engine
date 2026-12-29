/// <summary>
/// \brief This document details the Colors class, used for storing and accessing predetermined colors.
/// \ingroup DOCUMENTATION
/// 
/// \par Adding Custom Colors
/// 
/// To add a custom color to the colors class, you must first define it as follows in the header. This example is for a blue color:
/// 
/// 	static const Vect Blue;
/// 
/// Since the variable is static, we must then go to the Colors.cpp file and declare it:
/// 
/// const Vect Colors::Blue = Vect(0,0,1,1);
/// 
/// It's as simple as that.
/// 
/// \par Using Custom Colors
/// 
/// To use your custom colors, simple #include Colors.h and use it as follows:
/// 
/// 	Visualizer::showBSphere(getBSphere(), Colors::Green);
/// 
/// (See the Visualizer tutorial for more information on the Visualizer).
/// 
/// </summary>
class ColorsTutorial {};

