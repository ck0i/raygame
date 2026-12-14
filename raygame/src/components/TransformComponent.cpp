#include <raygame/components/TransformComponent.h>

namespace rg
{
	void TransformComponent::update(float deltaTime)
	{
	}

	void TransformComponent::setPosition(Vector3 position)
	{
		m_transform.setPosition(position);
	}

	void TransformComponent::setRotation(Vector3 rotation)
	{
		m_transform.setRotation(rotation);
	}

	void TransformComponent::setScale(Vector3 scale)
	{
		m_transform.setScale(scale);
	}
} // namespace rg