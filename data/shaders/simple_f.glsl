#version 460

layout (location = 0) out vec4 FragColour;

in vec3 interp_colour;
in vec3 frag_normal;
in vec3 frag_tangent;
in vec3 frag_bitangent;
in vec2 v_uv;
in vec3 world_position;

uniform vec3 cam_pos;

void main()
{
	FragColour = vec4(1.0, 1.0, 1.0, 1.0);
}
