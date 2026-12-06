#pragma once

#include <glm/glm.hpp>
#include "Transform.h"

#define MAX_DIRECTIONAL_LIGHTS 8
#define MAX_POINT_LIGHTS 8

class ShaderProgram;

struct DirectionalLight
{
	Transform transform;
	glm::vec3 colour = { 1.0f, 1.0f, 1.0f };
	float power = 1.0f;
};

struct PointLight
{
	Transform transform;
	glm::vec3 colour = { 1.0f, 1.0f, 1.0f };
	float attenuation = 5.f;
	float power = 1.0f;
};

void SetDirectionalLightUniform(ShaderProgram* shader_program, const DirectionalLight& light, size_t index);
void SetPointLightUniform(ShaderProgram* shader_program, const PointLight& light, size_t index);
