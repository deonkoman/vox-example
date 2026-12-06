#pragma once
#include "Transform.h"

class Camera
{
	glm::mat4 GetRotationMatrix() const;
public:
	Transform transform;
	float aspect = 1.0f;
	float vertical_fov = 45.f;
	float near_z = 0.01f;
	float far_z = 10000.0f;

	void SetAspectRatioFromResolution(float width, float height);

	// TODO: yanked from MeshInstance. make an object class or something?
	glm::vec3 GetPosition() const { return transform.position; }
	glm::vec3 GetRotation() const { return transform.rotation; }

	// TODO: also yanked from MeshInstance
	void SetPosition(const glm::vec3 new_position) { transform.position = new_position; }
	void SetRotation(const glm::vec3 new_rotation) { transform.rotation = new_rotation; }

	glm::mat4 GetViewMatrix() const;
	glm::mat4 GetPerspectiveMatrix() const;
	glm::mat4 GetVPMatrix() const;

	glm::vec3 GetForwardVector() const;
	glm::vec3 GetRightVector() const;
	glm::vec3 GetUpVector() const;
};