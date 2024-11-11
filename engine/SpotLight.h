#pragma once

#include "Light.h"

class SpotLight : public Light {
public:
	SpotLight(const glm::vec3& color, float intensity, const glm::vec3& direction, float cutoffAngle, float fallOff);
	void applyLightning() const override;
	glm::vec3 getDirection() const;

private:
	glm::vec3 direction;
	float cutoffAngle;
	float fallOff;
};
