#include <raygame/utils/Model.h>

#include <filesystem>

namespace rg
{
	Model::Model(const std::string& modelPath)
	{
		auto        path = std::filesystem::absolute(modelPath);
		std::string absolutePath(path.c_str());

		m_model = LoadModel(absolutePath.c_str());
	}

	Model::~Model()
	{
		UnloadModel(m_model);
	}

	void Model::draw(Transform3D transform)
	{
		auto position = transform.getPosition();
		auto tScale   = transform.getScale();

		Matrix rotation    = MatrixRotateXYZ(transform.getRotation());
		Matrix translation = MatrixTranslate(position.x, position.y, position.z);
		Matrix scale       = MatrixScale(tScale.x, tScale.y, tScale.z);

		m_model.transform = MatrixMultiply(
		    MatrixMultiply(scale, rotation), translation);

		DrawModel(m_model, Vector3Zero(), 1.0F, WHITE);
	}

	void Model::setTexture(rg::Texture& texture)
	{
		m_texture = &texture;
		SetMaterialTexture(&m_model.materials[0],
		    static_cast<int>(m_texture->getType()),
		    *m_texture->getTex2D());
	}
} // namespace rg