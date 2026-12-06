#pragma once

#include "Graphics.h"
#include <string>

class ShaderProgram;

class Texture
{
public:
	GLuint texture_id = 0;

	Texture(const std::string& path);
	~Texture();
	Texture(const Texture& other) = delete;
	Texture& operator=(const Texture& other) = delete;

	void BindTextureToUnit(ShaderProgram* shader, const std::string& var_name, int unit);
};