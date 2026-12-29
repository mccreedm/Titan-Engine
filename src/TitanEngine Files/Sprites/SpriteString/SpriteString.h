//SpriteString.h
//MM 2026

#ifndef _SpriteString
#define _SpriteString

#include "../SpriteFont/SpriteFont.h"
#include <list>

class SpriteString
{
private:
	using Glyph = TitanSprite;
	using GlyphCollection = std::list<Glyph*>;
public:
	SpriteString() = delete;
	SpriteString(SpriteFont* _sf, std::string s, int x, int y);
	SpriteString(const SpriteString&) = delete; //none for now
	SpriteString& operator=(const SpriteString&) = delete;
	virtual ~SpriteString();

	int getHeight() { return height; }
	int getWidth() { return width; }

	void changeTextScale(float scaleX, float scaleY);
	void changeSpacing(int _nS) { spacing = _nS; }
	void Set(int x, int y);
	void Set(SpriteFont* _sf, std::string s, int x, int y);
	void Render();

private:
	GlyphCollection glyphs;
	int height = 0;
	int width = 0;
	int posX = 0;
	int posY = 0;
	float scaleX = 3.0f;
	float scaleY = 3.0f;
	int spacing = 35;
};
#endif _SpriteString