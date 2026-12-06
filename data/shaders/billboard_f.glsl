#version 460

layout (location = 0) out vec4 FragColour;

in vec2 interpolated_uvs;
uniform sampler2D tex;

void main()
{
    if (texture(tex, interpolated_uvs).a < 0.5) discard;
    FragColour = texture(tex, interpolated_uvs);
}