#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

#include "Application.h"
#include "Application.h"
#include "Vertex.h"

class Mesh
{
	GLuint vert_buffer = 0;
	GLuint index_buffer = 0;
	size_t vert_count = 0;
	size_t index_count = 0;
	
public:
	Mesh();
	~Mesh();
	
	GLuint GetVertexBufferID() const { return vert_buffer; }
	GLuint GetIndexBufferID() const { return index_buffer; }
	
	size_t GetVertexCount() const { return vert_count; }
	size_t GetIndexCount() const { return index_count; }
	
	void BindBuffers() const;
	
	void DeleteBuffers() const;
	
	void RegenBuffers(const std::vector<glm::vec3>& in_points, const std::vector<int>& in_indicies);

	friend Mesh* MakeCubemapMesh();
};

Mesh* MakeCubemapMesh();