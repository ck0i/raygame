#include <raygame/ecs/Entity.h>

namespace rg
{
	Entity::Entity(Entity&& other) noexcept
	    : m_components(std::move(other.m_components))
	{
		for (auto& component : m_components)
			component->setOwner(*this);
	}

	Entity& Entity::operator=(Entity&& other) noexcept
	{
		if (&other == this) return *this;

		m_components = std::move(other.m_components);
		for (auto& component : m_components)
			component->setOwner(*this);

		return *this;
	}

	void Entity::update(float deltaTime)
	{
		for (auto& component : m_components)
			component->update(deltaTime);
	}
} // namespace rg