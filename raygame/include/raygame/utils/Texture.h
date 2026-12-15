#pragma once
#include <raylib.h>

#include <string>
#include <cstdint>

namespace rg
{
	/**
	 * @brief Defines the type of texture that has been loaded
	 */
	enum class TextureType : std::uint8_t
	{
		ALBEDO = 0, // Same as diffuse
		METALNESS,
		NORMAL,
		ROUGHNESS,
		OCCLUSION,
		EMISSION,
		HEIGHT,
		CUBEMAP,
		IRRADIANCE,
		PREFILTER,
		BRDF
	};

	/**
	 * @brief Holds different types of texture data
	 */
	class Texture
	{
	public:
		Texture(const Texture&)            = delete;
		Texture& operator=(const Texture&) = delete;

		Texture(Texture&& other) noexcept;
		Texture& operator=(Texture&& other) noexcept;

		/**
		 * @brief Loads a texture from a path
		 * @param texturePath Texture path on disk
		 * @param type Type of texture that has been loaded
		 */
		Texture(const std::string& texturePath, TextureType type);

		Texture() = default;
		~Texture();

		/**
		 * @brief Get the texture 2D
		 * @return Texture2D* Raylib texture 2D
		 */
		[[nodiscard]] Texture2D*       getTex2D() { return &m_texture; }
		[[nodiscard]] const Texture2D* getTex2D() const { return &m_texture; }

		/**
		 * @brief Get the texture type
		 * @return TextureType Texture type
		 */
		[[nodiscard]] TextureType getType() const { return m_type; }
		[[nodiscard]] bool        isValid() const { return m_texture.id != 0; }

	private:
		Texture2D   m_texture{};
		TextureType m_type{TextureType::ALBEDO};
	};
} // namespace rg
