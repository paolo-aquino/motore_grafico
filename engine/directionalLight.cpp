#include "engine.h"

ENG_API Eng::DirectionalLight::DirectionalLight(const std::string name, const unsigned int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular)
    : Eng::Light::Light(name, lightNumber, ambient, diffuse, specular) {}

ENG_API Eng::DirectionalLight::~DirectionalLight(void){}

bool ENG_API Eng::DirectionalLight::render(glm::mat4 matrix, void* data) {
    Light::render(matrix, data);
    return true;
}

void ENG_API Eng::DirectionalLight::setLocalMatrix(glm::mat4 matrix) {
    Light::setLocalMatrix(matrix);
}