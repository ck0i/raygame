#pragma once
#include <raymath.h>

namespace rg
{
	/**
	 * @brief 3D transform for 3D space
	 */
	class Transform3D
	{
	public:
		/**
		 * @brief Creates a new transform 3d with these values
		 * @param position Initial position
		 * @param rotation Initial rotation
		 * @param scale Initial scale
		 */
		Transform3D(Vector3 position, Vector3 rotation, Vector3 scale);
		Transform3D() = default;

		/**
		 * @brief Set the transform position
		 * @param position New position
		 */
		void setPosition(Vector3 position);

		/**
		 * @brief Set the transform rotation
		 * @param rotation New rotation
		 */
		void setRotation(Vector3 rotation);

		/**
		 * @brief Set the transform scale
		 * @param scale New scale
		 */
		void setScale(Vector3 scale);

		/**
		 * @brief Get the transform position
		 * @return Vector3 Current position
		 */
		[[nodiscard]] Vector3 getPosition() const { return m_position; }

		/**
		 * @brief Get the transform rotation
		 * @return Vector3 New rotation
		 */
		[[nodiscard]] Vector3 getRotation() const { return m_rotation; }

		/**
		 * @brief Get the transform scale
		 * @return Vector3 New scale
		 */
		[[nodiscard]] Vector3 getScale() const { return m_scale; }

	private:
		Vector3 m_position{.x = 0.0F, .y = 0.0F, .z = 0.0F};
		Vector3 m_rotation{.x = 0.0F, .y = 0.0F, .z = 0.0F};
		Vector3 m_scale{.x = 1.0F, .y = 1.0F, .z = 1.0F};
	};
} // namespace rg