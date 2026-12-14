#include <raygame/utils/Camera.h>

constexpr float   DEFAULT_CAMERA3D_FOV  = 45.0F;
constexpr float   DEFAULT_CAMERA2D_ZOOM = 1.0F;
constexpr Vector3 DEFAULT_WORLD_UP_VEC3 = Vector3(0.0F, 1.0F, 0.0F);

namespace rg
{
	CameraRender::CameraRender(Camera& camera)
	    : m_camera(&camera)
	{
		switch (m_camera->getDrawMode())
		{
		case CameraDrawMode::E3D:
			UpdateCamera(&m_camera->getCamera3D(), CAMERA_FIRST_PERSON);
			BeginMode3D(m_camera->getCamera3D());
			break;
		case CameraDrawMode::E2D:
			BeginMode2D(m_camera->getCamera2D());
			break;
		}
	}

	CameraRender::~CameraRender()
	{
		switch (m_camera->getDrawMode())
		{
		case CameraDrawMode::E3D:
			EndMode3D();
			break;
		case CameraDrawMode::E2D:
			EndMode2D();
			break;
		}
	}

	CameraDrawMode CameraRender::getDrawMode() const
	{
		return m_camera->getDrawMode();
	}

	Camera::Camera(Vector3 position, Vector3 rotation)
	{
		setPosition(position);
		setRotation(rotation);

		m_camera3D.up = DEFAULT_WORLD_UP_VEC3;
		setFOV(DEFAULT_CAMERA3D_FOV);
	}

	Camera::Camera()
	{
		setPosition({.x = 0.0F, .y = 0.0F, .z = 0.0F});
		setRotation({.x = 0.0F, .y = 0.0F, .z = 0.0F});

		m_camera3D.up = DEFAULT_WORLD_UP_VEC3;
		setFOV(DEFAULT_CAMERA3D_FOV);
	}

	Camera::Camera(Vector2 position, float rotation)
	    : m_drawMode(CameraDrawMode::E2D)
	{
		setPosition(position);
		setRotation(rotation);

		m_camera2D.zoom = DEFAULT_CAMERA2D_ZOOM;
	}

	void Camera::setPosition(Vector3 position)
	{
		m_camera3D.position = position;
	}

	void Camera::setPosition(Vector2 position)
	{
		m_camera2D.target = position;
	}

	void Camera::setRotation(Vector3 rotation)
	{
		m_camera3D.target = rotation;
	}

	void Camera::setRotation(float rotation)
	{
		m_camera2D.rotation = rotation;
	}

	void Camera::setCameraZoom(float zoom)
	{
		m_camera2D.zoom = zoom;
	}

	void Camera::setCameraOffset(Vector2 offset)
	{
		m_camera2D.offset = offset;
	}

	void Camera::setFOV(float fov)
	{
		m_camera3D.fovy = fov;
	}

	void Camera::setDrawMode(CameraDrawMode mode)
	{
		m_drawMode = mode;
	}

	CameraRender Camera::render()
	{
		return {*this};
	}

	void Camera::setPerspective(Camera3DPerspective perspective)
	{
		switch (perspective)
		{
		case Camera3DPerspective::PERSPECTIVE:
			m_camera3D.projection = CAMERA_PERSPECTIVE;
			break;
		case Camera3DPerspective::ORTHO:
			m_camera3D.projection = CAMERA_ORTHOGRAPHIC;
			break;
		}
	}
} // namespace rg