#include "Texture.h"
#include "ShaderProgram.h"
#include "IO.h"
#include "stb_image.h"

Texture::Texture(const std::string& path)
{
	int width, height, channel_count;
	stbi_set_flip_vertically_on_load(1);
	unsigned char* tex_data = stbi_load((path).c_str(), &width, &height, &channel_count, 0);

	glGenTextures(1, &texture_id);
	glBindTexture(GL_TEXTURE_2D, texture_id);


	if (channel_count == 3 || channel_count == 4)
	{
		GLenum tex_format = GL_RGBA;
		if (channel_count == 3)
			tex_format = GL_RGB;
		
		glTexImage2D(GL_TEXTURE_2D, 0, tex_format, width, height, 0, tex_format, GL_UNSIGNED_BYTE, tex_data);
	}
	else
	{
		// TODO: warn on weird texture
	}

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glBindTexture(GL_TEXTURE_2D, 0);

	stbi_image_free(tex_data);
}

Texture::~Texture()
{
	glDeleteTextures(1, &texture_id);
}

void Texture::BindTextureToUnit(ShaderProgram* shader, const std::string& var_name, int unit)
{
	glActiveTexture(GL_TEXTURE0 + unit);
	glBindTexture(GL_TEXTURE_2D, texture_id);
	shader->SetIntUniform(var_name, unit);
}
