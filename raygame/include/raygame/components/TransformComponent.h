#pragma once
#include <raygame/ecs/Entity.h>
#include <raygame/ecs/IComponent.h>

#include <raygame/math/Transform3D.h>

namespace rg
{
	/**
	 * @brief Handles 3D transform locations
	 */
	class TransformComponent final : public IComponent
	{
	public:
		TransformComponent(const TransformComponent&)            = delete;
		TransformComponent& operator=(const TransformComponent&) = delete;

		TransformComponent(TransformComponent&&)            = default;
		TransformComponent& operator=(TransformComponent&&) = default;

		TransformComponent()           = default;
		~TransformComponent() override = default;

		/**
		 * @brief Updates the transform component
		 * @param deltaTime Time in between frames
		 */
		void update(float deltaTime) override;

		/**
		 * @brief Set the transforms position
		 * @param position New position
		 */
		void setPosition(Vector3 position);

		/**
		 * @brief Sets the transforms rotation
		 * @param rotation New rotation
		 */
		void setRotation(Vector3 rotation);

		/**
		 * @brief Set the transform scale
		 * @param scale New scale
		 */
		void setScale(Vector3 scale);

		/**
		 * @brief Get the transforms position
		 * @return Vector3 Transforms current position
		 */
		[[nodiscard]] Vector3 getPosition() const { return m_transform.getPosition(); }

		/**
		 * @brief Get the transforms rotation
		 * @return Vector3 Current rotation
		 */
		[[nodiscard]] Vector3 getRotation() const { return m_transform.getRotation(); }

		/**
		 * @brief Get the transforms scale
		 * @return Vector3 Current scale
		 */
		[[nodiscard]] Vector3 getScale() const { return m_transform.getScale(); }

		/**
		 * @brief Get the underlying transform container data
		 * @return Transform3D Transform container data
		 */
		[[nodiscard]] Transform3D getTransform3D() const { return m_transform; }

	private:
		Transform3D m_transform;
	};
} // namespace rg