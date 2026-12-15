#include <raygame/utils/Model.h>

#include <filesystem>
#include <utility>

namespace rg
{
	Model::Model(const std::string& modelPath)
	{
		const std::string absolutePath = std::filesystem::absolute(modelPath).string();

		m_model = LoadModel(absolutePath.c_str());

		if (!IsModelValid(m_model))
			TraceLog(LOG_WARNING, "MODEL: Failed to load model: %s", absolutePath.c_str());
	}

	Model::Model(Model&& other) noexcept
	    : m_model(other.m_model), m_textures(std::move(other.m_textures))
	{
		other.m_model = {};
	}

	Model& Model::operator=(Model&& other) noexcept
	{
		if (this == &other) return *this;

		UnloadModel(m_model);
		m_model       = other.m_model;
		m_textures    = std::move(other.m_textures);
		other.m_model = {};

		return *this;
	}

	Model::~Model()
	{
		UnloadModel(m_model);
	}

	void Model::draw(Transform3D transform)
	{
		if (!IsModelValid(m_model)) return;

		auto position = transform.getPosition();
		auto tScale   = transform.getScale();

		Matrix rotation    = MatrixRotateXYZ(transform.getRotation());
		Matrix translation = MatrixTranslate(position.x, position.y, position.z);
		Matrix scale       = MatrixScale(tScale.x, tScale.y, tScale.z);

		m_model.transform = MatrixMultiply(
		    MatrixMultiply(scale, rotation), translation);

		DrawModel(m_model, Vector3Zero(), 1.0F, WHITE);
	}

	bool Model::setTexture(Texture&& texture)
	{
		if (!IsModelValid(m_model) || !texture.isValid()) return false;

		Texture* storedTexture = nullptr;
		for (auto& ownedTexture : m_textures)
		{
			if (ownedTexture.getType() == texture.getType())
			{
				ownedTexture  = std::move(texture);
				storedTexture = &ownedTexture;
				break;
			}
		}

		if (storedTexture == nullptr)
		{
			m_textures.push_back(std::move(texture));
			storedTexture = &m_textures.back();
		}

		SetMaterialTexture(&m_model.materials[0],
		    static_cast<int>(storedTexture->getType()),
		    *storedTexture->getTex2D());

		return true;
	}
} // namespace rg
