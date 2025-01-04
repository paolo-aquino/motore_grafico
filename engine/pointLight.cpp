#include "engine.h"

ENG_API Eng::PointLight::PointLight(const std::string name, const unsigned int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff)
    : Eng::Light::Light(name, lightNumber, ambient, diffuse, specular), m_cutOff{ cutOff } {}

ENG_API bool Eng::PointLight::render(glm::mat4 matrix, void* ptr) {
    glLightfv(getLightNumber(), GL_SPOT_CUTOFF, &m_cutOff);

    Light::render(matrix, ptr);

    return true;
}

/*
ENG_API void  Eng::PointLight::render()
{
    glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));
    Eng::Light::initLight();
    int lightNumber = Eng::Light::getLightNumber();

    glLightfv(lightNumber, GL_POSITION, glm::value_ptr(position));
    glLightfv(lightNumber, GL_SPOT_CUTOFF, cutoff);

    glLightf(lightNumber, GL_CONSTANT_ATTENUATION, m_constantAttenuation);
    glLightf(lightNumber, GL_LINEAR_ATTENUATION, m_linearAttenuation);
    glLightf(lightNumber, GL_QUADRATIC_ATTENUATION, m_quadraticAttenuation);
}
*/
