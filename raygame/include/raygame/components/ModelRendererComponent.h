#pragma once
#include <raygame/utils/Model.h>
#include <raygame/ecs/IComponent.h>
#include <raygame/ecs/Entity.h>

namespace rg
{
	/**
	 * @brief Renders models into the scene
	 */
	class ModelRendererComponent final : public IComponent
	{
	public:
		/**
		 * @brief Creates a new model renderer component
		 * @param model Model to initialize with
		 */
		ModelRendererComponent(Model& model);
		ModelRendererComponent() = default;

		/**
		 * @brief Updates the model renderer
		 * @param deltaTime Time in between frames
		 */
		void update(float deltaTime) override;

	private:
		Model* m_model{nullptr};
	};
} // namespace rg
