#pragma once

#include "Light.h"

class PointLight : public Light {
public:
	PointLight(const glm::vec3& color, float intensity, float attenuation);
	void applyLighting() const override;
	glm::vec3 getPosition() const;

private:
	float attenuation;
};