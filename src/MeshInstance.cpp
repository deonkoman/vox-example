#include "MeshInstance.h"

#include "Mesh.h"
#include "ShaderProgram.h"

#include "Graphics.h"

#include <glm/mat4x4.hpp>

#include "Application.h"
#include "Texture.h"
#include "glm/ext/matrix_transform.hpp"

void MeshInstance::Draw(ShaderProgram* shader, const glm::mat4& vp_matrix) const
{
	glm::mat4 model_matrix = GetModelMatrix();
	shader->SetMat4Uniform("model_matrix", model_matrix);
	shader->SetMat4Uniform("mvp_matrix", vp_matrix * model_matrix);

	if (use_backface_culling)
	{
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
	}
	else
	{
		glDisable(GL_CULL_FACE);
	}

	if (diffuse_texture != nullptr)
		diffuse_texture->BindTextureToUnit(shader, "diffuse_tex", 0);

	if (specular_texture != nullptr)
		specular_texture->BindTextureToUnit(shader, "specular_tex", 1);

	if (normal_texture != nullptr)
		normal_texture->BindTextureToUnit(shader, "normal_map", 2);

	mesh->BindBuffers();
	glDrawElements(GL_TRIANGLES, mesh->GetIndexCount(), GL_UNSIGNED_SHORT, 0);
	glBindTexture(GL_TEXTURE_2D, 0);
}

glm::mat4 MeshInstance::GetModelMatrix() const
{
	return transform.GetModelMatrix();
}
