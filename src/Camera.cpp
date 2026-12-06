#include "Camera.h"
#include "Camera.h"
#include "Camera.h"

#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_transform.hpp"

glm::mat4 Camera::GetRotationMatrix() const
{
	return transform.GetRotationMatrix();
}

void Camera::SetAspectRatioFromResolution(float width, float height)
{
	aspect = width / height;
}

glm::mat4 Camera::GetViewMatrix() const
{
	glm::mat4 view_matrix(1.0f);

	view_matrix = glm::translate(view_matrix, transform.position);
	view_matrix = glm::rotate(view_matrix, glm::radians(transform.rotation.z), { 0.0f, 0.0f, 1.0f });
	view_matrix = glm::rotate(view_matrix, glm::radians(transform.rotation.y), { 0.0f, 1.0f, 0.0f });
	view_matrix = glm::rotate(view_matrix, glm::radians(transform.rotation.x), { 1.0f, 0.0f, 0.0f });
	view_matrix = glm::inverse(view_matrix);

	return view_matrix;
}

glm::mat4 Camera::GetPerspectiveMatrix() const
{
	glm::mat4 perspective_matrix = glm::perspective(glm::radians(vertical_fov), aspect, near_z, far_z);

	return perspective_matrix;
}

glm::mat4 Camera::GetVPMatrix() const
{
	return GetPerspectiveMatrix() * GetViewMatrix();
}

glm::vec3 Camera::GetForwardVector() const
{
	return transform.GetForwardVector();
}

glm::vec3 Camera::GetRightVector() const
{
	return transform.GetRightVector();
}

glm::vec3 Camera::GetUpVector() const
{
	return transform.GetUpVector();
}
