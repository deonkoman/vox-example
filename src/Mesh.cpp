#include "Mesh.h"

#include <numeric>

#include "IO.h"

Mesh::Mesh()
{

}

Mesh::~Mesh()
{
	DeleteBuffers();
}

void Mesh::BindBuffers() const
{
	glBindBuffer(GL_ARRAY_BUFFER, vert_buffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
	EnableVertex();
}

void Mesh::DeleteBuffers() const
{
	glDeleteBuffers(1, &vert_buffer);
	glDeleteBuffers(1, &index_buffer);
}

void Mesh::RegenBuffers(const std::vector<glm::vec3>& in_points, const std::vector<int>& in_indicies)
{
	DeleteBuffers();

	std::vector<Vertex> vertices;
	vertices.reserve(in_points.size());

	std::vector<unsigned short> indicies;
	indicies.reserve(in_indicies.size());

	for (int i : in_indicies)
	{
		indicies.push_back(static_cast<unsigned short>(i));
	}

	for (auto& point : in_points)
	{
		Vertex new_vert;
		new_vert.position = point;
		new_vert.bitangent = glm::vec3(0);
		new_vert.colour = glm::vec3(0);
		new_vert.normal = glm::vec3(0);
		new_vert.tangent = glm::vec3(0);
		new_vert.uv = glm::vec2(0);

		vertices.push_back(new_vert);
	}

	vert_count = vertices.size();
	index_count = indicies.size();

	glGenBuffers(1, &vert_buffer);
	glBindBuffer(GL_ARRAY_BUFFER, vert_buffer);
	glBufferData(GL_ARRAY_BUFFER, vert_count * sizeof(Vertex), vertices.data(), GL_STATIC_READ);
	glBindBuffer(GL_ARRAY_BUFFER, 0); // unbind

	glGenBuffers(1, &index_buffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_count * sizeof(unsigned short), indicies.data(), GL_STATIC_READ);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); // unbind
}

Mesh* MakeCubemapMesh()
{
	Mesh* cb_mesh = new Mesh();

	std::vector<Vertex> vertices;

	// stolen from learn opengl
	float skybox_vertices[] =
	{
		-1.0f,  1.0f, -1.0f,
		-1.0f, -1.0f, -1.0f,
		1.0f, -1.0f, -1.0f,
		1.0f, -1.0f, -1.0f,
		1.0f,  1.0f, -1.0f,
		-1.0f,  1.0f, -1.0f,

		-1.0f, -1.0f,  1.0f,
		-1.0f, -1.0f, -1.0f,
		-1.0f,  1.0f, -1.0f,
		-1.0f,  1.0f, -1.0f,
		-1.0f,  1.0f,  1.0f,
		-1.0f, -1.0f,  1.0f,

		1.0f, -1.0f, -1.0f,
		1.0f, -1.0f,  1.0f,
		1.0f,  1.0f,  1.0f,
		1.0f,  1.0f,  1.0f,
		1.0f,  1.0f, -1.0f,
		1.0f, -1.0f, -1.0f,

		-1.0f, -1.0f,  1.0f,
		-1.0f,  1.0f,  1.0f,
		1.0f,  1.0f,  1.0f,
		1.0f,  1.0f,  1.0f,
		1.0f, -1.0f,  1.0f,
		-1.0f, -1.0f,  1.0f,

		-1.0f,  1.0f, -1.0f,
		1.0f,  1.0f, -1.0f,
		1.0f,  1.0f,  1.0f,
		1.0f,  1.0f,  1.0f,
		-1.0f,  1.0f,  1.0f,
		-1.0f,  1.0f, -1.0f,

		-1.0f, -1.0f, -1.0f,
		-1.0f, -1.0f,  1.0f,
		1.0f, -1.0f, -1.0f,
		1.0f, -1.0f, -1.0f,
		-1.0f, -1.0f,  1.0f,
		1.0f, -1.0f,  1.0f
	};

	unsigned short skybox_index[] =
	{
		0, 1, 2, 2, 3, 1,
		4, 5, 6, 6, 7, 5,
		8, 9, 10, 10, 11, 9,
		12, 13, 14, 14, 15, 13,
		16, 17, 18, 18, 19, 17,
		20, 21, 22, 22, 23, 21,
	};


	// format vertexes as the vertex class
	size_t cb_vert_count = sizeof(skybox_vertices) / sizeof(float) / 3;
	vertices.reserve(cb_vert_count);

	for (size_t i = 0; i < cb_vert_count; i++)
	{
		size_t vert = i * 3;
		vertices.push_back(Vertex
		{ 
			glm::vec3{ skybox_vertices[vert], skybox_vertices[vert + 1], skybox_vertices[vert + 2] },
			glm::vec3(0) , 
			glm::vec3(0) , 
			glm::vec3(0) , 
			glm::vec3(0) , 
			glm::vec2(0) 
		});
	}

	cb_mesh->vert_count = vertices.size();
	cb_mesh->index_count = sizeof(skybox_vertices) / sizeof(float);

	glGenBuffers(1, &cb_mesh->vert_buffer);
	glBindBuffer(GL_ARRAY_BUFFER, cb_mesh->vert_buffer);
	glBufferData(GL_ARRAY_BUFFER, cb_mesh->vert_count * sizeof(Vertex), vertices.data(), GL_STATIC_READ);
	glBindBuffer(GL_ARRAY_BUFFER, 0); // unbind

	glGenBuffers(1, &cb_mesh->index_buffer);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cb_mesh->index_buffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, cb_mesh->index_count * sizeof(unsigned short), skybox_index, GL_STATIC_READ);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); // unbind

	return cb_mesh;
}
