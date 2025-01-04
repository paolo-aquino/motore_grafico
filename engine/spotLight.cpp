#include "engine.h"

ENG_API Eng::SpotLight::SpotLight(const std::string name, const unsigned int lightNumber, const glm::vec4 ambient,
    const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff, const glm::vec3 direction)
    : Eng::PointLight::PointLight(name, lightNumber, ambient, diffuse, specular, cutOff),
          m_direction{ direction } {}

ENG_API bool Eng::SpotLight::render(glm::mat4 matrix, void* ptr) {
    glLightfv(getLightNumber(), GL_SPOT_DIRECTION, glm::value_ptr(glm::vec4(m_direction, 1.0f)));
    PointLight::render(matrix, NULL);

    return true;
}

/*
ENG_API void  Eng::SpotLight::render()
{
    glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));
    Eng::Light::initLight();
    int lightNumber = getLightNumber();

    glLightfv(lightNumber, GL_POSITION, glm::value_ptr(position));
    glLightfv(lightNumber, GL_SPOT_CUTOFF, cutoff);
    glLightfv(lightNumber, GL_SPOT_DIRECTION, glm::value_ptr(direction));

    glLightf(lightNumber, GL_CONSTANT_ATTENUATION, m_constantAttenuation);
    glLightf(lightNumber, GL_LINEAR_ATTENUATION, m_linearAttenuation);
    glLightf(lightNumber, GL_QUADRATIC_ATTENUATION, m_quadraticAttenuation);
}
*/
