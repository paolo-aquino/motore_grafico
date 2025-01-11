/**
 * @file		PointLight.cpp
 * @brief		Implementation of the PointLight class for managing point light properties, cutoff, and rendering in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#include "engine.h"
//

ENG_API Eng::PointLight::PointLight(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff)
	: Eng::Light::Light(name, lightNumber, ambient, diffuse, specular), m_cutOff{ cutOff } {}


bool ENG_API Eng::PointLight::render(glm::mat4 matrix, void* ptr) {
	glLightfv(getLightNumber(), GL_SPOT_CUTOFF, &m_cutOff);

	Light::render(matrix, ptr);

	return true;
}

void ENG_API Eng::PointLight::PointLight::setCutoff(float cutoff) {
	m_cutOff = cutoff;
}