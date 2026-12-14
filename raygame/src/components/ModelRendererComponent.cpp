#include <raygame/components/ModelRendererComponent.h>
#include <raygame/components/TransformComponent.h>

namespace rg
{
	ModelRendererComponent::ModelRendererComponent(Model& model)
	    : m_model(&model)
	{
	}

	void ModelRendererComponent::update(float deltaTime)
	{
		if (m_model == nullptr) return;

		auto* transform = getOwner()->getComponent<TransformComponent>(); // TODO: Move eventually
		if (transform == nullptr)
			return;

		m_model->draw(transform->getTransform3D());
	}
} // namespace rg