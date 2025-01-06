#include "engine.h"

ENG_API Eng::SpotLight::SpotLight(const std::string name, const unsigned int lightNumber, const glm::vec4 ambient,
    const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff, const glm::vec3 direction)
    : Eng::PointLight::PointLight(name, lightNumber, ambient, diffuse, specular, cutOff),
          m_direction{ direction } {}

bool ENG_API Eng::SpotLight::render(glm::mat4 matrix, void* ptr) {
    glLightfv(getLightNumber(), GL_SPOT_DIRECTION, glm::value_ptr(glm::vec4(m_direction, 1.0f)));
    PointLight::render(matrix, NULL);

    return true;
}