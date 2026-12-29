	//ScreenLog.h
	//MM 2026

	#ifndef _ScreenLog
	#define _ScreenLog

	#include "../Sprites/SpriteFont/SpriteFont.h"
	#include <list>

	class ScreenLog
	{
	private:
		static ScreenLog* ptrInstance; //our instance

		ScreenLog();
		ScreenLog(const ScreenLog&) = delete; //none for now
		ScreenLog& operator=(const ScreenLog&) = delete;
		virtual ~ScreenLog() = default;

		static ScreenLog& Instance() //our access reference
		{
			if (ptrInstance == nullptr)
				ptrInstance = new ScreenLog();
			return *ptrInstance;
		};

		int anchorX;
		int anchorY;
		static char DebugBuff[256];
		SpriteFont* sFont;
		using MessageCollection = std::list<std::string>;
		MessageCollection messages;

		friend class ScreenLogAttorney; //we can just let attorney do the talking
		void Render();
		static void Delete();

	public:
		static void Add(char* A, ...);
	};
	#endif _ScreenLog
