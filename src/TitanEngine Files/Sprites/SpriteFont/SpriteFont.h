//SpriteFont.cpp
//MM 2026
#ifndef _SpriteFont
#define _SpriteFont

#include <string>
#include <xmllite.h>
#include <map>
#include "Texture.h"
#include "../TitanSprite.h"

class SpriteFont
{
public:
	using Key = int;
	using Glyph = TitanSprite;

private:
	std::string Name;
	Texture* FontTexture;
	std::string defaultSpriteFontPath;
	using FontMap = std::map< Key, Glyph* >;
	FontMap fontmap;

	// Parse the XML file
	void XMLtoCollection(std::string filename);

	// Tool: Reads & converts an XML attribute into an int
	void ElementTextToInt(IXmlReader* pReader, int& out);

public:
	SpriteFont() = delete;
	SpriteFont(std::string path);
	~SpriteFont();
	SpriteFont(const SpriteFont&) = delete;
	SpriteFont& operator=(const SpriteFont&) = delete;

	Glyph* GetGlyph(char c);
};

#endif _SpriteFont