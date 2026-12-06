#version 460

layout (location = 0) in vec3 pos;

out vec3 tex_coords;
uniform mat4 vp_matrix;

void main()
{
    tex_coords = pos;
    gl_Position = vp_matrix * vec4(pos, 1.0);
}