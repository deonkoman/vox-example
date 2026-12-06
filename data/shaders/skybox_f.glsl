#version 460

layout (location = 0) out vec4 FragColour;

in vec3 tex_coords;
uniform samplerCube cubemap;

void main()
{
    FragColour = texture(cubemap, tex_coords);
}