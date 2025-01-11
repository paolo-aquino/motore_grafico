/**
 * @file		SpotLight.cpp
 * @brief		Implementation of the SpotLight class for managing spotlight properties, including direction and rendering in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#include "engine.h"
//

ENG_API Eng::SpotLight::SpotLight(const std::string name, const int lightNumber, const glm::vec4 ambient,
	const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff, const glm::vec3 direction)
	: Eng::PointLight::PointLight(name, lightNumber, ambient, diffuse, specular, cutOff),
	m_direction{ direction } {}


bool ENG_API Eng::SpotLight::render(glm::mat4 matrix, void* ptr) {
	glLightfv(getLightNumber(), GL_SPOT_DIRECTION, glm::value_ptr(glm::vec4(m_direction, 1.0f)));
	PointLight::render(matrix, NULL);

	return true;
}

void ENG_API Eng::SpotLight::test() {
    // Create a SpotLight instance
    glm::vec4 ambient(0.1f, 0.1f, 0.1f, 1.0f);
    glm::vec4 diffuse(0.8f, 0.8f, 0.8f, 1.0f);
    glm::vec4 specular(1.0f, 1.0f, 1.0f, 1.0f);
    float cutoff = 45.0f;
    glm::vec3 direction(1.0f, -1.0f, 0.0f);

    Eng::SpotLight spotLight("TestSpotLight", GL_LIGHT0, ambient, diffuse, specular, cutoff, direction);

    // Verify initial properties
    assert(spotLight.getName() == "TestSpotLight");
    assert(spotLight.getLightNumber() == GL_LIGHT0);

    // Test render method
    glm::mat4 mockMatrix = glm::mat4(1.0f);
    void* mockData = nullptr;
    bool renderSuccess = spotLight.render(mockMatrix, mockData);
    assert(renderSuccess);

    std::cout << "SpotLight class tests passed!" << std::endl;
}