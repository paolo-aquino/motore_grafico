#include "engine.h"

ENG_API Eng::DirectionalLight::DirectionalLight(const std::string name, const unsigned int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular)
    : Eng::Light::Light(name, lightNumber, ambient, diffuse, specular) {}

ENG_API Eng::DirectionalLight::~DirectionalLight(){}

ENG_API bool Eng::DirectionalLight::render(glm::mat4 matrix, void* ptr) {
    Light::render(matrix, ptr);
    return true;
}

ENG_API void Eng::DirectionalLight::setLocalMatrix(glm::mat4 matrix) {
    Light::setLocalMatrix(matrix);
}

/*
ENG_API void  Eng::DirectionalLight::render()
{
    glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));
    Eng::Light::initLight();
    int lightNumber = Eng::Light::getLightNumber();

    glLightfv(lightNumber, GL_POSITION, glm::value_ptr(direction));
    glLightfv(lightNumber, GL_SPOT_CUTOFF, cutoff);

    glLightf(lightNumber, GL_CONSTANT_ATTENUATION, m_constantAttenuation);
    glLightf(lightNumber, GL_LINEAR_ATTENUATION, m_linearAttenuation);
    glLightf(lightNumber, GL_QUADRATIC_ATTENUATION, m_quadraticAttenuation);
}
*/
