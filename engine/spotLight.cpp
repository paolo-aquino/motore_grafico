#include "engine.h"

ENG_API Eng::SpotLight::SpotLight(const std::string name, const unsigned int lightNumber)
        : Eng::Light::Light(name, lightNumber),
          position{ 0.0f, 0.0f, 0.0f }, direction{0.0f, 0.0f, 0.0f }, cutoff{ 0.0f }{}

ENG_API Eng::SpotLight::SpotLight(const std::string name, const unsigned int lightNumber, const float x, const float y, const float z, const float cutoff)
        : Eng::Light::Light(name, lightNumber),
          position{ x, y, z }, cutoff{ cutoff }{}

ENG_API Eng::SpotLight::SpotLight(const std::string name, const unsigned int lightNumber, const glm::vec3 position, const float cutoff)
        : Eng::Light::Light(name, lightNumber),
          position{ position }, cutoff{ cutoff }{}

ENG_API Eng::SpotLight::~SpotLight(){}

ENG_API glm::vec4  Eng::SpotLight::getPosition() const{  return glm::vec4(position);}

ENG_API float  Eng::SpotLight::getCutOff() const{  return cutoff;}

ENG_API void  Eng::SpotLight::setPosition(float x, float y, float z){  position = glm::vec4{ x, y, z , 1.0f};}
ENG_API void  Eng::SpotLight::setCutOff(float cutoff){  this->cutoff = cutoff;}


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