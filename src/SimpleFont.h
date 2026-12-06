#pragma once

#include <vector>

struct Glyph
{
	float advance = -1;
	float left, right, up, down;
	float uMin, uMax, vMin, vMax;
};

struct TextVert
{
	float xPos;
	float yPos;
	float u;
	float v;
};

class SimpleFont
{
	std::vector<Glyph> glyphs;
	int baseOffset = 32;
public:
	void CreateFontData(const char* csvName, int atlasSize);
	void CreateFontData(const char* csvName, int atlasWidth, int atlasHeight);

	float GetStringWidth(const char* text) const;

	std::vector<TextVert> CreateVertsFromString(const char* text, float size = 1.0f) const;

};