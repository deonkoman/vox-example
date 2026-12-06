#include "SimpleFont.h"
#include <climits>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <map>


std::vector<std::string> BreakUpByChar(std::string input, char barrierChar)
{
	std::vector<std::string> strings;
	std::string currentString;

	for (int i = 0; i < input.size(); i++)
	{
		if (input[i] != barrierChar)
		{
			currentString.push_back(input[i]);
		}
		else
		{
			strings.push_back(currentString);
			currentString.clear();
		}
	}
	if (currentString.size() > 0)
	{
		strings.push_back(currentString);
	}
	return strings;
}

void SimpleFont::CreateFontData(const char* csvName, int atlasSize)
{
	CreateFontData(csvName, atlasSize, atlasSize);
}

void SimpleFont::CreateFontData(const char* csvName, int atlasWidth, int atlasHeight)
{
	glyphs.clear();
	std::map<unsigned char, Glyph> tempGlyphMap;

	std::ifstream inputFile(csvName);

	if (!inputFile.is_open())
	{
		std::cout << "Error: Couldn't open file: \"" << csvName << "\".\n";
		return;
	}

	int lowestGlyph = INT_MAX;
	int highestGlyph = -1;
	while (!inputFile.eof())
	{
		std::string thisLine;
		std::getline(inputFile, thisLine);
		Glyph thisGlyph;
		std::vector<std::string> numbers = BreakUpByChar(thisLine, ',');
		if (numbers.size() != 10) continue;

		int glyphValue = std::stoi(numbers[0]);
		thisGlyph.advance = std::stof(numbers[1]);
		thisGlyph.left = std::stof(numbers[2]);
		thisGlyph.down = std::stof(numbers[3]);
		thisGlyph.right = std::stof(numbers[4]);
		thisGlyph.up = std::stof(numbers[5]);

		thisGlyph.uMin = std::stof(numbers[6]) / atlasWidth;
		thisGlyph.vMin = 1.0f - (std::stof(numbers[7]) / atlasHeight);
		thisGlyph.uMax = std::stof(numbers[8]) / atlasWidth;
		thisGlyph.vMax = 1.0f - (std::stof(numbers[9]) / atlasHeight);
		if (glyphValue < lowestGlyph) lowestGlyph = glyphValue;
		if (glyphValue > highestGlyph) highestGlyph = glyphValue;
		tempGlyphMap[(unsigned char)glyphValue] = thisGlyph;
	}

	baseOffset = lowestGlyph;
	glyphs.resize(highestGlyph - lowestGlyph + 1);

	for (auto& thisPair : tempGlyphMap)
	{
		glyphs[thisPair.first - lowestGlyph] = thisPair.second;
	}

}

float SimpleFont::GetStringWidth(const char* text) const
{
	float size = 0.0f;
	for (const char* i = text; *i != '\0'; i++)
	{
		size += glyphs[*i - baseOffset].advance;
	}
	return size;
}

std::vector<TextVert> SimpleFont::CreateVertsFromString(const char* text, float size) const
{
	std::vector<TextVert> vertData;
	vertData.reserve(strlen(text) * 6);

	float posX = 0;
	float posY = 0;
	for (const char* i = text; *i != '\0'; i++)
	{
		const Glyph& thisGlyph = glyphs[*i - baseOffset];

		TextVert topLeft;
		topLeft.xPos = (posX + thisGlyph.left) * size;
		topLeft.yPos = (posY + thisGlyph.up) * size;
		topLeft.u = thisGlyph.uMin;
		topLeft.v = thisGlyph.vMax;

		TextVert topRight;
		topRight.xPos = (posX + thisGlyph.right) * size;
		topRight.yPos = (posY + thisGlyph.up) * size;
		topRight.u = thisGlyph.uMax;
		topRight.v = thisGlyph.vMax;

		TextVert bottomLeft;
		bottomLeft.xPos = (posX + thisGlyph.left) * size;
		bottomLeft.yPos = (posY + thisGlyph.down) * size;
		bottomLeft.u = thisGlyph.uMin;
		bottomLeft.v = thisGlyph.vMin;

		TextVert bottomRight;
		bottomRight.xPos = (posX + thisGlyph.right) * size;
		bottomRight.yPos = (posY + thisGlyph.down) * size;
		bottomRight.u = thisGlyph.uMax;
		bottomRight.v = thisGlyph.vMin;

		vertData.push_back(topLeft);
		vertData.push_back(topRight);
		vertData.push_back(bottomLeft);
		vertData.push_back(topRight);
		vertData.push_back(bottomRight);
		vertData.push_back(bottomLeft);

		posX += thisGlyph.advance;
	}
	return vertData;
}


