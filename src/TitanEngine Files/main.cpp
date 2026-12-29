
#include "Titan.h"

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
{          
	// start the game  
	Titan::Run();

	// "clean-up"... (not really for these demos)
	Titan::TerminateEngine();

	return 0;                                       
}