#pragma once
#include <raylib.h>
#include <raymath.h>

#include <cstdint>

namespace rg
{
	/**
	 * @brief Cameras perspective
	 */
	enum class Camera3DPerspective : std::uint8_t
	{
		PERSPECTIVE = 0,
		ORTHO
	};

	/**
	 * @brief 3D camera
	 */
	class Camera3D
	{
	public:
		/**
		 * @brief
		 * @param position
		 * @param rotation
		 */
		Camera3D(Vector3 position, Vector3 rotation);
		Camera3D();

		/**
		 * @brief Set the cameras perspective
		 * @param perspective Camera perspective
		 */
		void setPerspective(Camera3DPerspective perspective);

		/**
		 * @brief Set the cameras position
		 * @param position Camera position
		 */
		void setPosition(Vector3 position);

		/**
		 * @brief Set the camera rotation
		 * @param rotation Camera rotation
		 */
		void setRotation(Vector3 rotation);

		/**
		 * @brief Updates the camera
		 */
		void updateCamera();

		/**
		 * @brief Set the camera FOV
		 * @param fov Camera FOV
		 */
		void setFOV(float fov);

		/**
		 * @brief Get the camera position
		 * @return Vector3 Camera position
		 */
		[[nodiscard]] Vector3 getPosition() const { return m_camera.position; }

		/**
		 * @brief Get the camera rotation
		 * @return Vector3 Camera rotation
		 */
		[[nodiscard]] Vector3 getRotation() const { return m_camera.target; }

		/**
		 * @brief Get the cameras FOV
		 * @return float Camera FOV
		 */
		[[nodiscard]] float getFOV() const { return m_camera.fovy; }

		/**
		 * @brief Get the raw raylib camera
		 * @return const Camera& Raylib camera
		 */
		[[nodiscard]] const Camera& getCamera() { return m_camera; }

		/**
		 * @brief Get the raw raylib camera
		 * @return const Camera& Raylib camera
		 */
		[[nodiscard]] Camera* getCameraPtr() { return &m_camera; }

	private:
		Camera m_camera{};
	};
} // namespace rg