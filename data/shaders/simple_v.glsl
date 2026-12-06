#version 460

layout (location = 0) in vec3 pos;
layout (location = 1) in vec3 colour;
layout (location = 2) in vec3 normal;
layout (location = 3) in vec3 tangent;
layout (location = 4) in vec3 bitangent;
layout (location = 5) in vec2 uv;

out vec3 interp_colour;
out vec3 frag_normal;
out vec3 frag_tangent;
out vec3 frag_bitangent;
out vec3 world_position;
out vec2 v_uv;

uniform float aspect;
uniform mat4 model_matrix;
uniform mat4 mvp_matrix;

void main()
{
	interp_colour = colour;
	
	frag_normal = normalize(vec4(model_matrix * vec4(normal, 0.0)).xyz);
	frag_tangent = normalize(vec4(model_matrix * vec4(tangent, 0.0)).xyz);
	frag_bitangent = normalize(vec4(model_matrix * vec4(bitangent, 0.0)).xyz);

	world_position = vec4(model_matrix * vec4(pos, 1.0)).xyz;

	v_uv = uv;

	gl_Position = vec4(mvp_matrix * vec4(pos, 1.0));
}