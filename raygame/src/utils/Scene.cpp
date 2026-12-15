#include <raygame/utils/Scene.h>

namespace rg
{
	void Scene::update(float deltaTime)
	{
		for (auto& [entityId, entity] : m_entities)
			entity.update(deltaTime);

		for (auto& system : m_systems)
			system->update(*this, deltaTime);
	}

	void Scene::render()
	{
		for (auto& [entityId, entity] : m_entities)
			entity.render();
	}

	EntityId Scene::addEntity(Entity& entity)
	{
		m_nextEntityId++;
		m_entities.emplace(m_nextEntityId, std::move(entity));
		return m_nextEntityId;
	}

	void Scene::removeEntity(EntityId entityId)
	{
		if (m_entities.contains(entityId))
			m_entities.erase(entityId);
	}

	Entity* Scene::getEntity(EntityId entityId)
	{
		auto iter = m_entities.find(entityId);
		if (iter == m_entities.end())
			return nullptr;

		return &iter->second;
	}
} // namespace rg
