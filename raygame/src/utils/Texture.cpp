#include <raygame/utils/Texture.h>

#include <filesystem>
#include <print>

namespace rg
{
	Texture::Texture(const std::string& texturePath, TextureType type)
	    : m_type(type)
	{
		auto        path = std::filesystem::absolute(texturePath);
		std::string absolutePath(path.c_str());

		m_texture = LoadTexture(absolutePath.c_str());

		if (m_texture.id == 0)
		{
			std::println("Texture is null {}", m_texture.id);
		}
	}

	Texture::~Texture()
	{
		UnloadTexture(m_texture);
	}
} // namespace rg