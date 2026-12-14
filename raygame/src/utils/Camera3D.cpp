#include <raygame/utils/Camera3D.h>

namespace rg
{
	Camera3D::Camera3D(Vector3 position, Vector3 rotation)
	{
		setPosition(position);
		setRotation(rotation);

		m_camera.up = Vector3(0.0F, 1.0F, 0.0F);
		setFOV(45.0F);
	}

	Camera3D::Camera3D()
	{
		setPosition({.x = 0.0F, .y = 0.0F, .z = 0.0F});
		setRotation({.x = 0.0F, .y = 0.0F, .z = 0.0F});

		m_camera.up = Vector3(0.0F, 1.0F, 0.0F);
		setFOV(45.0F);
	}

	void Camera3D::setPosition(Vector3 position)
	{
		m_camera.position = position;
	}

	void Camera3D::setRotation(Vector3 rotation)
	{
		m_camera.target = rotation;
	}

	void Camera3D::setFOV(float fov)
	{
		m_camera.fovy = fov;
	}

	void Camera3D::updateCamera()
	{
		UpdateCamera(&m_camera, CAMERA_FIRST_PERSON);
	}

	void Camera3D::setPerspective(Camera3DPerspective perspective)
	{
		switch (perspective)
		{
		case Camera3DPerspective::PERSPECTIVE:
			m_camera.projection = CAMERA_PERSPECTIVE;
			break;
		case Camera3DPerspective::ORTHO:
			m_camera.projection = CAMERA_ORTHOGRAPHIC;
			break;
		}
	}
} // namespace rg