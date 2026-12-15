#pragma once
#include <raygame/ecs/IComponent.h>

#include <concepts>
#include <memory>
#include <utility>
#include <vector>

namespace rg
{
	/**
	 * @brief Basic entity, stores components and updates them each frame
	 */
	class Entity
	{
	public:
		Entity(const Entity&)            = delete;
		Entity& operator=(const Entity&) = delete;

		Entity(Entity&& other) noexcept;
		Entity& operator=(Entity&& other) noexcept;

		Entity()  = default;
		~Entity() = default;

		bool operator==(const Entity& other) const = default;

		/**
		 * @brief Adds a new component to the entity
		 * @tparam T Component type
		 * @tparam Args Component argument types
		 * @param args Component args
		 * @return T* Component pointer
		 */
		template <std::derived_from<IComponent> T, typename... Args>
		T* addComponent(Args&&... args)
		{
			auto component    = std::make_unique<T>(std::forward<Args>(args)...);
			T*   componentPtr = component.get();

			m_components.push_back(std::move(component));
			componentPtr->setOwner(*this);

			return componentPtr;
		}

		/**
		 * @brief Get an existing component from the entity
		 * @tparam T Component type
		 * @return T* Component pointer
		 */
		template <typename T>
		T* getComponent()
		{
			for (auto& component : m_components)
			{
				if (T* result = dynamic_cast<T*>(component.get()))
					return result;
			}

			return nullptr;
		}

		/**
		 * @brief Updates all the components
		 * @param deltaTime Time in between frames
		 */
		void update(float deltaTime);
		void render();

	private:
		friend class IComponent;

		std::vector<std::unique_ptr<IComponent>> m_components;
	};
} // namespace rg