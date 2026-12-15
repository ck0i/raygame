#include <raygame/utils/Texture.h>

#include <filesystem>
#include <utility>

namespace rg
{
	Texture::Texture(const std::string& texturePath, TextureType type)
	    : m_type(type)
	{
		const std::string absolutePath = std::filesystem::absolute(texturePath).string();

		m_texture = LoadTexture(absolutePath.c_str());

		if (m_texture.id == 0)
			TraceLog(LOG_WARNING, "TEXTURE: Failed to load texture: %s", absolutePath.c_str());
	}

	Texture::Texture(Texture&& other) noexcept
	    : m_texture(other.m_texture), m_type(other.m_type)
	{
		other.m_texture = {};
		other.m_type    = TextureType::ALBEDO;
	}

	Texture& Texture::operator=(Texture&& other) noexcept
	{
		if (this == &other) return *this;

		UnloadTexture(m_texture);
		m_texture       = other.m_texture;
		m_type          = other.m_type;
		other.m_texture = {};
		other.m_type    = TextureType::ALBEDO;

		return *this;
	}

	Texture::~Texture()
	{
		UnloadTexture(m_texture);
	}
} // namespace rg
