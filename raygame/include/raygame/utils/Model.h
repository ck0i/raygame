#pragma once
#include <raylib.h>

#include <raygame/math/Transform3D.h>
#include <raygame/utils/Texture.h>

#include <string>

namespace rg
{
	using RayLibModel = Model;

	/**
	 * @brief Holds model data, and gives access to quickly draw the model
	 */
	class Model
	{
	public:
		Model(const Model&)            = delete;
		Model& operator=(const Model&) = delete;

		Model(Model&&)            = default;
		Model& operator=(Model&&) = default;

		/**
		 * @brief Loads a new model from a target path
		 * @param modelPath Models path on disk
		 */
		Model(const std::string& modelPath);
		Model() = default;
		~Model();

		/**
		 * @brief Draws the model using the specified transform
		 * @param transform Model transform
		 */
		void draw(Transform3D transform);

		/**
		 * @brief Set the model texture
		 * @param texture New model texture
		 */
		void setTexture(rg::Texture& texture);

	private:
		RayLibModel  m_model{};
		rg::Texture* m_texture{nullptr};
	};
} // namespace rg