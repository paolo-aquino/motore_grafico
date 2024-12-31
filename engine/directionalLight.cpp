#include "engine.h"

ENG_API Eng::DirectionalLight::DirectionalLight(const std::string name, const unsigned int lightNumber)
        : Eng::Light::Light(name, lightNumber),
          position{ 0.0f, 0.0f, 0.0f, 0.0f}{}

ENG_API Eng::DirectionalLight::DirectionalLight(const std::string name, const unsigned int lightNumber, const float x, const float y, const float z)
        : Eng::Light::Light(name, lightNumber),
          direction{ x, y, z, 0.0f}{}

ENG_API Eng::DirectionalLight::~DirectionalLight(){}

ENG_API glm::vec4  Eng::DirectionalLight::getDirection() const{  return glm::vec4(position);}
ENG_API void  Eng::DirectionalLight::setDirection(float x, float y, float z){direction = glm::vec4{ x, y, z , 0.0f};}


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