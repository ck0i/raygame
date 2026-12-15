#pragma once

namespace rg
{
	class Scene;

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

		virtual void update(Scene& scene, float deltaTime) = 0;
	};
} // namespace rg
