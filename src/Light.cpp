#include "Lights.h"
#include "Graphics.h"
#include "ShaderProgram.h"
#include <string>

void SetDirectionalLightUniform(ShaderProgram* shader_program, const DirectionalLight& light, size_t index)
{
	std::string var_name;
	std::string element = "directional_light_list[" + std::to_string(index) + "].";
	GLint var_location = 0;

	glm::vec3 light_dir = light.transform.GetForwardVector();

	var_name = element + "dir";
	var_location = glGetUniformLocation(shader_program->GetID(), var_name.c_str());
	glUniform3f(var_location, light_dir.x, light_dir.y, light_dir.z);

	var_name = element + "colour";
	var_location = glGetUniformLocation(shader_program->GetID(), var_name.c_str());
	glUniform3f(var_location, light.colour.x, light.colour.y, light.colour.z);

	var_name = element + "power";
	var_location = glGetUniformLocation(shader_program->GetID(), var_name.c_str());
	glUniform1f(var_location, light.power);
}

void SetPointLightUniform(ShaderProgram* shader_program, const PointLight& light, size_t index)
{
	std::string var_name;
	std::string element = "point_light_list[" + std::to_string(index) + "].";
	GLint var_location = 0;

	var_name = element + "pos";
	var_location = glGetUniformLocation(shader_program->GetID(), var_name.c_str());
	glUniform3f(var_location, light.transform.position.x, light.transform.position.y, light.transform.position.z);

	var_name = element + "colour";
	var_location = glGetUniformLocation(shader_program->GetID(), var_name.c_str());
	glUniform3f(var_location, light.colour.x, light.colour.y, light.colour.z);

	var_name = element + "attenuation";
	var_location = glGetUniformLocation(shader_program->GetID(), var_name.c_str());
	glUniform1f(var_location, light.attenuation);

	var_name = element + "power";
	var_location = glGetUniformLocation(shader_program->GetID(), var_name.c_str());
	glUniform1f(var_location, light.power);
}