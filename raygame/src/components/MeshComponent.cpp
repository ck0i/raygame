#include <raygame/components/MeshComponent.h>
#include <raygame/components/TransformComponent.h>

namespace rg
{
	MeshComponent::MeshComponent(Model& model)
	    : m_model(&model)
	{
	}

	void MeshComponent::update(float deltaTime)
	{
	}

	void MeshComponent::render()
	{
		if (m_model == nullptr) return;

		auto* transform = getOwner()->getComponent<TransformComponent>();
		if (transform == nullptr)
			return;

		m_model->draw(transform->getTransform3D());
	}

	void MeshComponent::setModel(Model& model)
	{
		m_model = &model;
	}
} // namespace rg