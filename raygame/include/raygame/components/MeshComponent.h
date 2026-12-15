#pragma once
#include <raygame/utils/Model.h>
#include <raygame/ecs/IComponent.h>
#include <raygame/ecs/Entity.h>

namespace rg
{
	/**
	 * @brief Renders models into the scene
	 */
	class MeshComponent final : public IComponent
	{
	public:
		/**
		 * @brief Creates a new model renderer component
		 * @param model Model to initialize with
		 */
		MeshComponent(Model& model);
		MeshComponent() = default;

		/**
		 * @brief Updates the model renderer
		 * @param deltaTime Time in between frames
		 */
		void update(float deltaTime) override;
		void render() override;

		/**
		 * @brief Set the mesh model to a different one
		 * @param model New model
		 */
		void setModel(Model& model);

	private:
		Model* m_model{nullptr};
	};
} // namespace rg
