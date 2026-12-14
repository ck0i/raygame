#include <raygame/math/Transform3D.h>

namespace rg
{
	Transform3D::Transform3D(const Vector3 position, const Vector3 rotation, const Vector3 scale)
	    : m_position(position), m_rotation(rotation), m_scale(scale)
	{
	}

	void Transform3D::setPosition(Vector3 position)
	{
		m_position = position;
	}

	void Transform3D::setRotation(Vector3 rotation)
	{
		m_rotation = rotation;
	}

	void Transform3D::setScale(Vector3 scale)
	{
		m_scale = scale;
	}
} // namespace rg