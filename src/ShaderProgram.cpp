#include "ShaderProgram.h"
#include "IO.h"
#include <glm/matrix.hpp>
#include <iostream>

#include "Mesh.h"

ShaderProgram::ShaderProgram(const std::string& vert_path, const std::string& frag_path)
{
	bool load_success = true;

	vert_shader = glCreateShader(GL_VERTEX_SHADER);
	frag_shader = glCreateShader(GL_FRAGMENT_SHADER);

	shader_program = glCreateProgram();

	std::string vert_source = LoadStringFromFile(vert_path + ".glsl");
	std::string frag_source = LoadStringFromFile(frag_path + ".glsl");

	if (vert_source.empty() || frag_source.empty())
	{
		std::cout << "Could load vertex or fragment shaders!\n";
		load_success = false;
	}
	else
	{
		const char* vert_source_c = vert_source.c_str();
		glShaderSource(vert_shader, 1, &vert_source_c, nullptr);
		glCompileShader(vert_shader);
		GLchar report[512];
		GLint success;
		glGetShaderiv(vert_shader, GL_COMPILE_STATUS, &success);

		if (success == GL_FALSE)
		{
			glGetShaderInfoLog(vert_shader, 512, nullptr, report);
			std::cout << "Couldn't compile vertex shaders:\n";
			std::cout << report << '\n';
			load_success = false;
		}

		const char* frag_source_c = frag_source.c_str();
		glShaderSource(frag_shader, 1, &frag_source_c, nullptr);
		glCompileShader(frag_shader);
		glGetShaderiv(frag_shader, GL_COMPILE_STATUS, &success);

		if (success == GL_FALSE)
		{
			glGetShaderInfoLog(vert_shader, 512, nullptr, report);
			std::cout << "Couldn't compile fragment shaders:\n";
			std::cout << report << '\n';
			load_success = false;
		}

		glAttachShader(shader_program, vert_shader);
		glAttachShader(shader_program, frag_shader);

		glLinkProgram(shader_program);
		glGetProgramiv(shader_program, GL_LINK_STATUS, &success);
		
		if (success == GL_FALSE)
		{
			glGetProgramInfoLog(shader_program, 512, nullptr, report);
			std::cout << "Couldn't link \"" << vert_path << "\" and \"" << frag_path << "\":\n";
			std::cout << report << '\n';
			load_success = false;
		}
	}

	if (load_success)
	{
		std::cout << "Shaders compiled and linked successfully.\n";
	}
	else
	{
		glDeleteShader(vert_shader);
		glDeleteShader(frag_shader);
		glDeleteProgram(shader_program);
	}
}

ShaderProgram::~ShaderProgram()
{
	glDeleteShader(vert_shader);
	glDeleteShader(frag_shader);
	glDeleteProgram(shader_program);
}

void ShaderProgram::Use() const
{
	glUseProgram(shader_program);
}

void ShaderProgram::SetFloatUniform(std::string var_name, float val) const
{
	GLuint var_location = glGetUniformLocation(shader_program, var_name.c_str());
	glUniform1f(var_location, val);
}

void ShaderProgram::SetVec3Uniform(std::string var_name, const glm::vec3& val) const
{
	GLuint var_location = glGetUniformLocation(shader_program, var_name.c_str());
	glUniform3f(var_location, val.x, val.y, val.z);
}

void ShaderProgram::SetMat4Uniform(std::string var_name, const glm::mat4& val) const
{
	GLuint var_location = glGetUniformLocation(shader_program, var_name.c_str());
	glUniformMatrix4fv(var_location, 1, GL_FALSE, &val[0][0]);
}

void ShaderProgram::SetIntUniform(std::string var_name, int val) const
{
	GLuint var_location = glGetUniformLocation(shader_program, var_name.c_str());
	glUniform1i(var_location, val);
}
