#include <raygame/utils/Camera.h>

constexpr float   DEFAULT_CAMERA3D_FOV  = 45.0F;
constexpr float   DEFAULT_CAMERA2D_ZOOM = 1.0F;
constexpr Vector3 DEFAULT_WORLD_UP_VEC3 = Vector3(0.0F, 1.0F, 0.0F);

namespace rg
{
	CameraRender::CameraRender(Camera& camera)
	    : m_camera(&camera), m_mode(camera.getDrawMode())
	{
		switch (m_mode)
		{
		case CameraDrawMode::E3D:
			BeginMode3D(m_camera->getCamera3D());
			break;
		case CameraDrawMode::E2D:
			BeginMode2D(m_camera->getCamera2D());
			break;
		}
	}

	CameraRender::~CameraRender()
	{
		switch (m_mode)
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
		return m_mode;
	}

	Camera::Camera(Vector3 position, Vector3 target)
	{
		initializeCamera3D(position, target);
		initializeCamera2D({.x = 0.0F, .y = 0.0F}, 0.0F);
	}

	Camera::Camera()
	{
		initializeCamera3D({.x = 0.0F, .y = 0.0F, .z = 0.0F}, {.x = 0.0F, .y = 0.0F, .z = 0.0F});
		initializeCamera2D({.x = 0.0F, .y = 0.0F}, 0.0F);
	}

	Camera::Camera(Vector2 target, float rotation)
	    : m_drawMode(CameraDrawMode::E2D)
	{
		initializeCamera3D({.x = 0.0F, .y = 0.0F, .z = 0.0F}, {.x = 0.0F, .y = 0.0F, .z = 0.0F});
		initializeCamera2D(target, rotation);
	}

	void Camera::initializeCamera3D(Vector3 position, Vector3 target)
	{
		m_camera3D.position   = position;
		m_camera3D.target     = target;
		m_camera3D.up         = DEFAULT_WORLD_UP_VEC3;
		m_camera3D.fovy       = DEFAULT_CAMERA3D_FOV;
		m_camera3D.projection = CAMERA_PERSPECTIVE;
	}

	void Camera::initializeCamera2D(Vector2 target, float rotation)
	{
		m_camera2D.target   = target;
		m_camera2D.offset   = {.x = 0.0F, .y = 0.0F};
		m_camera2D.rotation = rotation;
		m_camera2D.zoom     = DEFAULT_CAMERA2D_ZOOM;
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

	void Camera::setPosition(Vector3 position)
	{
		m_camera3D.position = position;
	}

	void Camera::setTarget(Vector3 target)
	{
		m_camera3D.target = target;
	}

	void Camera::setCameraTarget(Vector2 target)
	{
		m_camera2D.target = target;
	}

	void Camera::setCameraRotation(float rotation)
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

	void Camera::updateFirstPerson()
	{
		UpdateCamera(&m_camera3D, CAMERA_FIRST_PERSON);
	}

	CameraRender Camera::render()
	{
		return {*this};
	}
} // namespace rg
