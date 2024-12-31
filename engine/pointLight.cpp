#include "engine.h"

ENG_API Eng::PointLight::PointLight(const std::string name, const unsigned int lightNumber)
    : Eng::Light::Light(name, lightNumber),
    position{ 0.0f, 0.0f, 0.0f, 1.0f}, cutoff{ 180.0f }{}

ENG_API Eng::PointLight::PointLight(const std::string name, const unsigned int lightNumber, const float x, const float y, const float z)
    : Eng::Light::Light(name, lightNumber),
    position{ x, y, z, 1.0f}, cutoff{ 180 }{}

ENG_API Eng::PointLight::~PointLight(){}

ENG_API glm::vec4  Eng::PointLight::getPosition() const{    return glm::vec4(position);}
ENG_API float Eng::PointLight::getCutOff() const{    return cutoff;}


ENG_API void  Eng::PointLight::setPosition(float x, float y, float z){position = glm::vec4{ x, y, z , 1.0f};}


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