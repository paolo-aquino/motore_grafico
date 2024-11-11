#pragma once

#include <memory>
#include "Texture.h"
#include "glm/glm.hpp"

class Material {
public:
	Material(const glm::vec3& color, float shininess);

	void apply() const;
	void setDiffuseTexture(const std::shared_ptr<Texture>& texture);
	void setSpecularTexture(const std::shared_ptr<Texture>& texture);

private:
	glm::vec3 color;
	float shininess;
	std::shared_ptr<Texture> diffuseTexture;
	std::shared_ptr<Texture> specularTexture;
};
