#include "engine.h" 

ENG_API Eng::Light::Light(const std::string name, const unsigned int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular) 
    : Eng::Node::Node{ name }, m_lightNumber{ lightNumber }, m_ambient{ ambient }, m_diffuse{ diffuse }, m_specular{ specular },
	m_position{ 0.0f, 0.0f, 0.0f, 1.0f }, m_constantAttenuation{ 1.0f }, m_linearAttenuation{ 0.0f }, m_quadraticAttenuation{ 0.0f },
	m_intensity{ 7.0f } 
{
    //TODO questo da inserire nell'init
	glEnable(GL_LIGHTING);
	glEnable(m_lightNumber);
	glLightModelf(GL_LIGHT_MODEL_LOCAL_VIEWER, 1.0f);
}

ENG_API Eng::Light::~Light(void) {
	Eng::Light::nextNumber--;
}

ENG_API void Eng::Light::setFinalPosition() {
    glm::mat4 finalMatrix{ getFinalMatrix() };
    glm::vec4 finalPosition{ finalMatrix[3] };
    m_position = finalPosition;
}

ENG_API void Eng::Light::setPosition(glm::vec4 position) {
    m_position = position;
}

ENG_API glm::vec4 Eng::Light::getPosition() const {
    return m_position;
}

ENG_API void Eng::Light::setLocalMatrix(glm::mat4 local) {
    Eng::Node::setLocalMatrix(local);

    setFinalPosition();
}

ENG_API unsigned int Eng::Light::nextNumber{ 0 };

ENG_API unsigned int Eng::Light::getNextLightNumber() {
    return GL_LIGHT0 + Light::nextNumber++;
}

ENG_API unsigned int Eng::Light::getLightNumber() const {
    return m_lightNumber;
}

ENG_API float Eng::Light::getConstantAttenuation() const { return m_constantAttenuation; }
ENG_API float Eng::Light::getLinearAttenuation() const { return m_linearAttenuation; }
ENG_API float Eng::Light::getQuadraticAttenuation() const { return m_quadraticAttenuation; }

ENG_API void Eng::Light::setConstantAttenuation(float constantAttenuation) { m_constantAttenuation = constantAttenuation; }
ENG_API void Eng::Light::setLinearAttenuation(float linearAttenuation) { m_linearAttenuation = linearAttenuation; }
ENG_API void Eng::Light::setQuadraticAttenuation(float quadraticAttenuation) { m_quadraticAttenuation = quadraticAttenuation; }
ENG_API void Eng::Light::setIntensity(float intensity) { m_intensity = intensity; }

ENG_API void Eng::Light::initLight() {
    GLenum lightId = GL_LIGHT0 + m_lightNumber;
    glEnable(lightId);

    glLightfv(m_lightNumber, GL_AMBIENT, glm::value_ptr(m_ambient));
    glLightfv(m_lightNumber, GL_DIFFUSE, glm::value_ptr(m_diffuse * m_intensity));
    glLightfv(m_lightNumber, GL_SPECULAR, glm::value_ptr(m_specular));
}

ENG_API bool Eng::Light::render(glm::mat4 matrix, void* ptr) {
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
