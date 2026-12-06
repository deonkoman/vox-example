#include "Transform.h"

#include "glm/ext/matrix_transform.hpp"

glm::mat4 Transform::GetModelMatrix() const
{
	glm::mat4 model_matrix(1.0f);

	model_matrix = glm::translate(model_matrix, position);
	model_matrix = glm::rotate(model_matrix, glm::radians(rotation.z), { 0.0f, 0.0f, 1.0f });
	model_matrix = glm::rotate(model_matrix, glm::radians(rotation.y), { 0.0f, 1.0f, 0.0f });
	model_matrix = glm::rotate(model_matrix, glm::radians(rotation.x), { 1.0f, 0.0f, 0.0f });
	model_matrix = glm::scale(model_matrix, scale);

	return model_matrix;
}

glm::mat4 Transform::GetRotationMatrix() const
{
	glm::mat4 rotation_matrix(1.0f);

	rotation_matrix = glm::rotate(rotation_matrix, glm::radians(rotation.z), { 0.0f, 0.0f, 1.0f });
	rotation_matrix = glm::rotate(rotation_matrix, glm::radians(rotation.y), { 0.0f, 1.0f, 0.0f });
	rotation_matrix = glm::rotate(rotation_matrix, glm::radians(rotation.x), { 1.0f, 0.0f, 0.0f });

	return rotation_matrix;
}

glm::vec3 Transform::GetForwardVector() const
{
	glm::vec4 f = GetRotationMatrix() * glm::vec4{ 0.0f, 0.0f, -1.0f, 0.0f };
	return f;
}

glm::vec3 Transform::GetRightVector() const
{
	glm::vec4 r = GetRotationMatrix() * glm::vec4{ 1.0f, 0.0f, 0.0f, 0.0f };
	return r;
}

glm::vec3 Transform::GetUpVector() const
{
	glm::vec4 u = GetRotationMatrix() * glm::vec4{ 0.0f, 1.0f, 0.0f, 0.0f };
	return u;
}