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
	 * @brief Defines the mode this camera will draw in
	 */
	enum class CameraDrawMode : std::uint8_t
	{
		E3D = 0,
		E2D
	};

	/**
	 * @brief Raygame camera abstraction, handles both 2D and 3D cameras
	 */
	class Camera
	{
	public:
		/**
		 * @brief
		 * @param position
		 * @param rotation
		 */
		Camera(Vector3 position, Vector3 rotation);
		Camera();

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
		[[nodiscard]] Vector3 getPosition() const { return m_camera3D.position; }

		/**
		 * @brief Get the camera rotation
		 * @return Vector3 Camera rotation
		 */
		[[nodiscard]] Vector3 getRotation() const { return m_camera3D.target; }

		/**
		 * @brief Get the cameras FOV
		 * @return float Camera FOV
		 */
		[[nodiscard]] float getFOV() const { return m_camera3D.fovy; }

		/**
		 * @brief Get the raw raylib camera
		 * @return Camera& Raylib camera
		 */
		[[nodiscard]] Camera3D& getCamera3D() { return m_camera3D; }

		/**
		 * @brief Get the raw raylib camera
		 * @return Camera& Raylib camera
		 */
		[[nodiscard]] Camera2D& getCamera2D() { return m_camera2D; }

		/**
		 * @brief Get the cameras draw mode
		 * @return CameraDrawMode Camera draw mode
		 */
		[[nodiscard]] CameraDrawMode getDrawMode() { return m_drawMode; }

	private:
		Camera3D m_camera3D{};
		Camera2D m_camera2D{};

		CameraDrawMode m_drawMode{CameraDrawMode::E3D};
	};
} // namespace rg