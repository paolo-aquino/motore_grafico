/**
 * @file		DirectionalLight.cpp
 * @brief		Implementation of the DirectionalLight class for managing directional light properties and rendering in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#include "engine.h"
//

ENG_API Eng::DirectionalLight::DirectionalLight(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular)
	: Eng::Light::Light(name, lightNumber, ambient, diffuse, specular) {}

ENG_API Eng::DirectionalLight::~DirectionalLight(void) {}

bool ENG_API Eng::DirectionalLight::render(glm::mat4 matrix, void* data) {
    Light::render(matrix, data);
    return true;
}

void ENG_API Eng::DirectionalLight::setTransform(glm::mat4 matrix) {
    Light::setTransform(matrix);
}