#pragma once

#include "Node.h"
#include <glm/glm.hpp>

class Light : public Node {
public:
	Light(const glm::vec3& color, float intensity);
	virtual void applyLighting() const = 0;

protected:
	glm::vec3 color;
	float intensity;
};