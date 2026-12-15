#pragma once
#include <raylib.h>

#include <raygame/ecs/Entity.h>
#include <raygame/utils/Camera.h>

#include <map>
#include <cstdint>

namespace rg
{
	using EntityId = std::uint32_t;

	/**
	 * @brief Holds entities, and logic for managing information
	 */
	class Scene
	{
	public:
		Scene() = default;

		/**
		 * @brief Updates the scene
		 * @param deltaTime Time in between frames
		 */
		void update(float deltaTime);

		/**
		 * @brief Adds a new entity to the scene
		 * @param entity New entity
		 */
		EntityId addEntity(Entity& entity);

		/**
		 * @brief Removes an entity from the scene
		 * @param entityId Entity to remove
		 */
		void removeEntity(EntityId entityId);

		/**
		 * @brief Get the entity in the scene
		 * @param entityId Target entity
		 * @return Entity* Found entity
		 */
		[[nodiscard]] Entity* getEntity(EntityId entityId);

	private:
		std::map<EntityId, Entity> m_entities;

		std::uint32_t m_nextEntityId{};
	};
} // namespace rg