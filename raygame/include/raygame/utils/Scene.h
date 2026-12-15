#pragma once
#include <raygame/ecs/Entity.h>
#include <raygame/ecs/ISystem.h>

#include <map>
#include <memory>
#include <vector>
#include <cstdint>
#include <concepts>
#include <utility>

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
		void render();

		/**
		 * @brief Adds a new entity to the scene
		 * @param entity New entity
		 */
		EntityId addEntity(Entity& entity);

		template <std::derived_from<ISystem> T, typename... Args>
		T* addSystem(Args&&... args)
		{
			auto system    = std::make_unique<T>(std::forward<Args>(args)...);
			T*   systemPtr = system.get();

			m_systems.push_back(std::move(system));

			return systemPtr;
		}

		[[nodiscard]] std::map<EntityId, Entity>&       getEntities() { return m_entities; }
		[[nodiscard]] const std::map<EntityId, Entity>& getEntities() const { return m_entities; }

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
		std::map<EntityId, Entity>            m_entities;
		std::vector<std::unique_ptr<ISystem>> m_systems;

		std::uint32_t m_nextEntityId{};
	};
} // namespace rg
