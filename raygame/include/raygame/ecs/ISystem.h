#pragma once
#include <raygame/ecs/Entity.h>
#include <raygame/ecs/IComponent.h>

#include <vector>

namespace rg
{
	/**
	 * @brief Specific implementation for systems. Takes targeted components, and transforms/updates them.
	 */
	class ISystem
	{
	public:
		ISystem(const ISystem&)            = delete;
		ISystem& operator=(const ISystem&) = delete;

		ISystem(ISystem&&)            = default;
		ISystem& operator=(ISystem&&) = default;

		ISystem()          = default;
		virtual ~ISystem() = default;

		/**
		 * @brief Updates the component systems
		 * @param entities List of entities
		 */
		virtual void update(const std::vector<Entity>& entities) = 0;
	};
} // namespace rg