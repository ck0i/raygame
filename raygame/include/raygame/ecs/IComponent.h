#pragma once

// TODO: Extend the IComponent class to support Start initializing to clean up constant usage of calling getComponent

namespace rg
{
	class Entity;

	/**
	 * @brief Basic component system, stores data to be updated each frame
	 */
	class IComponent
	{
	public:
		IComponent(const IComponent&)            = delete;
		IComponent& operator=(const IComponent&) = delete;

		IComponent(IComponent&&)            = default;
		IComponent& operator=(IComponent&&) = default;

		IComponent()          = default;
		virtual ~IComponent() = default;

		/**
		 * @brief Defines the way the component should update
		 * @param deltaTime Time in between frames
		 */
		virtual void update(float deltaTime) = 0;
		virtual void render() {}

		/**
		 * @brief Get components owner
		 * @return Entity* Components owner
		 */
		[[nodiscard]] Entity* getOwner() { return m_owner; }

	protected:
		/**
		 * @brief Set the components entity owner
		 * @param entity Entity that owns the component
		 */
		void setOwner(Entity& entity) { m_owner = &entity; };

	private:
		friend class Entity;

		Entity* m_owner{nullptr};
	};
} // namespace rg