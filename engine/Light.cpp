#include "engine.h" 

ENG_API Eng::Light::Light(const std::string name, const unsigned int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular) 
    : Eng::Node::Node{ name }, m_lightNumber{ lightNumber }, m_ambient{ ambient }, m_diffuse{ diffuse }, m_specular{ specular },
	m_position{ 0.0f, 0.0f, 0.0f, 1.0f }, m_constantAttenuation{ 1.0f }, m_linearAttenuation{ 0.0f }, m_quadraticAttenuation{ 0.0f },
	m_intensity{ 7.0f } 
{
	glEnable(m_lightNumber);
}

ENG_API Eng::Light::~Light(void) {
	Eng::Light::nextNumber--;
}

void ENG_API Eng::Light::setFinalPosition() {
    glm::mat4 finalMatrix{ getFinalMatrix() };
    glm::vec4 finalPosition{ finalMatrix[3] };
    m_position = finalPosition;
}

void ENG_API Eng::Light::setPosition(glm::vec4 position) {
    m_position = position;
}

glm::vec4 ENG_API Eng::Light::getPosition() const {
    return m_position;
}

void ENG_API Eng::Light::setLocalMatrix(glm::mat4 local) {
    Eng::Node::setLocalMatrix(local);

    setFinalPosition();
}

unsigned int ENG_API Eng::Light::nextNumber{ 0 };

unsigned int ENG_API Eng::Light::getNextLightNumber() {
    return GL_LIGHT0 + Light::nextNumber++;
}

unsigned int ENG_API Eng::Light::getLightNumber() const {
    return m_lightNumber;
}

float ENG_API Eng::Light::getConstantAttenuation() const { return m_constantAttenuation; }
float ENG_API Eng::Light::getLinearAttenuation() const { return m_linearAttenuation; }
float ENG_API Eng::Light::getQuadraticAttenuation() const { return m_quadraticAttenuation; }

void ENG_API Eng::Light::setConstantAttenuation(float constantAttenuation) { m_constantAttenuation = constantAttenuation; }
void ENG_API Eng::Light::setLinearAttenuation(float linearAttenuation) { m_linearAttenuation = linearAttenuation; }
void ENG_API Eng::Light::setQuadraticAttenuation(float quadraticAttenuation) { m_quadraticAttenuation = quadraticAttenuation; }
void ENG_API Eng::Light::setIntensity(float intensity) { m_intensity = intensity; }

bool ENG_API Eng::Light::render(glm::mat4 matrix, void* ptr) {
    glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));

    glLightfv(m_lightNumber, GL_AMBIENT, glm::value_ptr(m_ambient));
    glLightfv(m_lightNumber, GL_DIFFUSE, glm::value_ptr(m_diffuse * m_intensity));
    glLightfv(m_lightNumber, GL_SPECULAR, glm::value_ptr(m_specular));

    glLightfv(m_lightNumber, GL_CONSTANT_ATTENUATION, &m_constantAttenuation);
    glLightfv(m_lightNumber, GL_LINEAR_ATTENUATION, &m_linearAttenuation);
    glLightfv(m_lightNumber, GL_QUADRATIC_ATTENUATION, &m_quadraticAttenuation);

    glLightfv(m_lightNumber, GL_POSITION, glm::value_ptr(glm::vec4(0.0f, 0.0f, 0.0f, m_position.w)));

    return true;
}