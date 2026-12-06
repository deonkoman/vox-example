#include "AssetManager.h"
#include "Mesh.h"
#include "ShaderProgram.h"
#include "Texture.h"
#include "IO.h"
#include <iostream>
#include <memory>

AssetManager::~AssetManager() = default;

bool AssetManager::LoadShader(const std::string& name, const std::string& vert_path, const std::string& frag_path)
{
	if (shader_map.find(name) == shader_map.end())
	{
		std::string full_vert_path = DATA_SHADER_DIR + vert_path;
		std::string full_frag_path = DATA_SHADER_DIR + frag_path;
		shader_map.insert({ name, ShaderInfo{{std::make_unique<ShaderProgram>(full_vert_path, full_frag_path)}, full_vert_path, full_frag_path }});
		return true;
	}

	return false;
}

bool AssetManager::LoadTexture(const std::string& name, const std::string& path)
{
	if (texture_map.find(name) == texture_map.end())
	{
		std::string full_path = DATA_ROOT_DIR + path;
		texture_map.insert({ name, TextureInfo{{std::make_unique<Texture>(full_path)}, full_path}});
		return true;
	}

	return false;
}

ShaderProgram* AssetManager::GetShader(const std::string& name)
{
	if (shader_map.find(name) == shader_map.end())
	{
		std::cout << "ERROR: Couldn't load shader program \"" + name + "\"\n";
		return nullptr;
	}

	return shader_map.at(name).data.get();
}

Texture* AssetManager::GetTexture(const std::string& name)
{
	if (texture_map.find(name) == texture_map.end())
	{
		std::cout << "ERROR: Couldn't load texture \"" + name + "\"\n";
		return nullptr;
	}

	return texture_map.at(name).data.get();
}