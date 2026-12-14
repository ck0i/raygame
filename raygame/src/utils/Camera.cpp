#include <raygame/utils/Camera.h>

namespace rg
{
	Camera::Camera(Vector3 position, Vector3 rotation)
	{
		setPosition(position);
		setRotation(rotation);

		m_camera3D.up = Vector3(0.0F, 1.0F, 0.0F);
		setFOV(45.0F);
	}

	Camera::Camera()
	{
		setPosition({.x = 0.0F, .y = 0.0F, .z = 0.0F});
		setRotation({.x = 0.0F, .y = 0.0F, .z = 0.0F});

		m_camera3D.up = Vector3(0.0F, 1.0F, 0.0F);
		setFOV(45.0F);
	}

	void Camera::setPosition(Vector3 position)
	{
		m_camera3D.position = position;
	}

	void Camera::setRotation(Vector3 rotation)
	{
		m_camera3D.target = rotation;
	}

	void Camera::setFOV(float fov)
	{
		m_camera3D.fovy = fov;
	}

	void Camera::updateCamera()
	{
		UpdateCamera(&m_camera3D, CAMERA_FIRST_PERSON);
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