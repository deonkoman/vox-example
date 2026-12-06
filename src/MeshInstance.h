#pragma once

#include "Transform.h"

class Texture;
class Mesh;
class ShaderProgram;
class Cubemap;
class Application;

class MeshInstance
{
public:
	Application* owner = nullptr;
	Transform transform;
	bool use_backface_culling = false;
	Mesh* mesh = nullptr;
	Texture* diffuse_texture = nullptr;
	Texture* specular_texture = nullptr;
	Texture* normal_texture = nullptr;
	Cubemap* skybox_texture = nullptr;

	MeshInstance(Mesh* mesh) : mesh(mesh) {}
	MeshInstance(Application* owner, Mesh* mesh, Texture* diffuse_texture, Texture* specular_texture, Texture* normal_texture) :
	owner(owner), mesh(mesh), diffuse_texture(diffuse_texture), specular_texture(specular_texture), normal_texture(normal_texture) {}

	void Draw(ShaderProgram* shader, const glm::mat4& vp_matrix) const;

	glm::vec3 GetPosition() const { return transform.position; }
	glm::vec3 GetRotation() const { return transform.rotation; }
	glm::vec3 GetScale() const { return transform.scale; }

	void SetPosition(const glm::vec3 new_position) { transform.position = new_position; }
	void SetRotation(const glm::vec3 new_rotation) { transform.rotation = new_rotation; }
	void SetScale(const glm::vec3 new_scale) { transform.scale = new_scale; }

	glm::mat4 GetModelMatrix() const;
};
