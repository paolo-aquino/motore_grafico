#pragma once

#include "Light.h"

class DirectionalLigth : public Light {
public:
	DirectionalLigth(const glm::vec3& color, float intensity, const glm::vec3& direction);
	void applyLighting() const override;
	glm::vec3 getDirection() const;

private:
	glm::vec3 direction;
};