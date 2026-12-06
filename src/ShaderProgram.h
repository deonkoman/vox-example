#pragma once
#include "glad/glad.h"
#include "glm/fwd.hpp"
#include <string>


class ShaderProgram
{
	GLuint shader_program = 0;
	GLuint vert_shader = 0;
	GLuint frag_shader = 0;
public:
	ShaderProgram(const std::string& vert_path, const std::string& frag_path);
	~ShaderProgram();
	ShaderProgram(const ShaderProgram& other) = delete;
	ShaderProgram& operator=(const ShaderProgram& other) = delete;
	
	GLuint GetID() const { return shader_program; }

	void Use() const;

	void SetFloatUniform(std::string var_name, float val) const;
	void SetVec3Uniform(std::string var_name, const glm::vec3& val) const;
	void SetMat4Uniform(std::string var_name, const glm::mat4& val) const;
	void SetIntUniform(std::string var_name, int val) const;
};
