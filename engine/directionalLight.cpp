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

void ENG_API Eng::DirectionalLight::test() {
    // Create a DirectionalLight instance
    glm::vec4 ambient(0.1f, 0.1f, 0.1f, 1.0f);
    glm::vec4 diffuse(0.8f, 0.8f, 0.8f, 1.0f);
    glm::vec4 specular(1.0f, 1.0f, 1.0f, 1.0f);
    Eng::DirectionalLight dirLight("TestDirectionalLight", GL_LIGHT0, ambient, diffuse, specular);

    // Verify initial properties
    assert(dirLight.getName() == "TestDirectionalLight");
    assert(dirLight.getLightNumber() == GL_LIGHT0);

    // Test setting transform
    glm::mat4 transform = glm::rotate(glm::mat4(1.0f), glm::radians(45.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    dirLight.setTransform(transform);
    glm::mat4 finalTransform = dirLight.getTransform();
    assert(finalTransform == transform);

    // Test render method
    glm::mat4 mockMatrix = glm::mat4(1.0f);
    void* mockData = nullptr;
    bool renderSuccess = dirLight.render(mockMatrix, mockData);
    assert(renderSuccess);

    std::cout << "DirectionalLight class tests passed!" << std::endl;
}