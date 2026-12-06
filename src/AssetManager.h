#pragma once
#include <memory>
#include <string>
#include <unordered_map>

class Mesh;
class ShaderProgram;
class Texture;
class Cubemap;

class AssetManager
{
	template <typename T>
	struct AssetInfo
	{
		std::unique_ptr<T> data;
	};

	struct ShaderInfo : public AssetInfo<ShaderProgram>
	{
		std::string vert_path;
		std::string frag_path;
	};

	struct TextureInfo : public AssetInfo<Texture>
	{
		std::string path;
	};

	std::unordered_map<std::string, ShaderInfo> shader_map;
	std::unordered_map<std::string, TextureInfo> texture_map;
public:
	AssetManager() = default;
	~AssetManager();

	bool LoadShader(const std::string& name, const std::string& vert_path, const std::string& frag_path);
	bool LoadTexture(const std::string& name, const std::string& path);

	ShaderProgram* GetShader(const std::string& name);
	Texture* GetTexture(const std::string& name);
};