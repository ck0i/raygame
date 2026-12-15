#pragma once
#include <raylib.h>
#include <raymath.h>

#include <cstdint>

namespace rg
{
	class Camera;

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
	 * @brief Handles camera rendering for both 2D and 3D
	 * Wraps BeginDrawMode and EndDrawMode in a RAII wrapper handles per frame begin, and ends rendering when out of scope
	 * Usage: Place inside a if statement, or a scope block and the camera will automatically handle ending the drawmode
	 */
	class CameraRender
	{
	public:
		CameraRender(const CameraRender&)            = delete;
		CameraRender& operator=(const CameraRender&) = delete;

		CameraRender(CameraRender&&)            = delete;
		CameraRender& operator=(CameraRender&&) = delete;

		/**
		 * @brief Starts rendering from the cameras target draw mode
		 * @param camera Target camera to render with
		 */
		CameraRender(Camera& camera);
		~CameraRender();

		/**
		 * @brief Tells the renderer, it can render, as the camera is not nullptr
		 * @return true Camera exists and can render
		 * @return false Camera does not exit and cant render
		 */
		explicit operator bool() const { return m_camera != nullptr; }

		/**
		 * @brief Get the cameras draw mode
		 * @return CameraDrawMode Camera draw mode
		 */
		[[nodiscard]] CameraDrawMode getDrawMode() const;

	private:
		Camera*        m_camera{nullptr};
		CameraDrawMode m_mode{CameraDrawMode::E3D};
	};

	/**
	 * @brief Raygame camera abstraction, handles both 2D and 3D cameras
	 */
	class Camera
	{
	public:
		Camera(Vector3 position, Vector3 target);

		/**
		 * @brief Default constructs a 3D camera
		 */
		Camera();

		Camera(Vector2 target, float rotation);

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

		void setTarget(Vector3 target);
		void setCameraTarget(Vector2 target);
		void setCameraRotation(float rotation);

		/**
		 * @brief Set the camera 2D zoom
		 * @param zoom Camera zoom
		 */
		void setCameraZoom(float zoom);

		/**
		 * @brief Set the camera 2D offset
		 * @param offset New camera offset
		 */
		void setCameraOffset(Vector2 offset);

		/**
		 * @brief Set the camera FOV
		 * @param fov Camera FOV
		 */
		void setFOV(float fov);

		/**
		 * @brief Set cameras draw mode
		 * @param mode New draw mode
		 */
		void setDrawMode(CameraDrawMode mode);
		void updateFirstPerson();

		/**
		 * Begins rendering using this camera
		 */
		CameraRender render();

		/**
		 * @brief Get the camera position
		 * @return Vector3 Camera position
		 */
		[[nodiscard]] Vector3 getPosition() const { return m_camera3D.position; }
		[[nodiscard]] Vector3 getTarget() const { return m_camera3D.target; }
		[[nodiscard]] Vector2 getCameraTarget() const { return m_camera2D.target; }
		[[nodiscard]] float   getCameraRotation() const { return m_camera2D.rotation; }
		[[nodiscard]] float   getCameraZoom() const { return m_camera2D.zoom; }
		[[nodiscard]] Vector2 getCameraOffset() const { return m_camera2D.offset; }

		/**
		 * @brief Get the cameras FOV
		 * @return float Camera FOV
		 */
		[[nodiscard]] float getFOV() const { return m_camera3D.fovy; }

		/**
		 * @brief Get the raw raylib camera
		 * @return Camera& Raylib camera
		 */
		[[nodiscard]] Camera3D&       getCamera3D() { return m_camera3D; }
		[[nodiscard]] const Camera3D& getCamera3D() const { return m_camera3D; }

		/**
		 * @brief Get the raw raylib camera
		 * @return Camera& Raylib camera
		 */
		[[nodiscard]] Camera2D&       getCamera2D() { return m_camera2D; }
		[[nodiscard]] const Camera2D& getCamera2D() const { return m_camera2D; }

		/**
		 * @brief Get the cameras draw mode
		 * @return CameraDrawMode Camera draw mode
		 */
		[[nodiscard]] CameraDrawMode getDrawMode() const { return m_drawMode; }

	private:
		void initializeCamera3D(Vector3 position, Vector3 target);
		void initializeCamera2D(Vector2 target, float rotation);

		Camera3D m_camera3D{};
		Camera2D m_camera2D{};

		CameraDrawMode m_drawMode{CameraDrawMode::E3D};
	};
} // namespace rg
