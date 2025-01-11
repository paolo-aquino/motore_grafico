/**
 * @file		Light.cpp
 * @brief		Implementation of the Light class for managing light properties, attenuation, and rendering in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#include "engine.h"
//
ENG_API Eng::Light::Light(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular)
	: Eng::Node::Node{ name }, m_lightNumber{ lightNumber }, m_ambient{ ambient }, m_diffuse{ diffuse }, m_specular{ specular },
	m_constantAttenuation{ 1.0f }, m_linearAttenuation{ 0.0f }, m_quadraticAttenuation{ 0.0f },
	m_intensity{ 0.0f }
{
	glm::mat4 finalMatrix{ getFinalMatrix() };
	glm::vec3 finalPosition{ finalMatrix[3] };
	m_position = finalPosition;
	glEnable(GL_LIGHTING);
	glEnable(lightNumber);
	glLightModelf(GL_LIGHT_MODEL_LOCAL_VIEWER, 1.0f);
}

ENG_API Eng::Light::~Light(void) {
	Eng::Light::nextNumber--;
}

void ENG_API Eng::Light::setPosition() {
	glm::mat4 finalMatrix{ getFinalMatrix() };
	glm::vec3 finalPosition{ finalMatrix[3] };
	m_position = finalPosition;
}

void ENG_API Eng::Light::setPosition(glm::vec3 position) {
	m_position = position;
}

glm::vec3 ENG_API Eng::Light::getPosition() {
	return m_position;
}


void ENG_API Eng::Light::setTransform(glm::mat4 transform) {
	Node::setTransform(transform);
	setPosition();
}

int ENG_API Eng::Light::nextNumber{ 0 };
int ENG_API Eng::Light::getNextLightNumber() {
	return GL_LIGHT0 + Light::nextNumber++;
}

int ENG_API Eng::Light::getLightNumber() {
	return m_lightNumber;
}

float ENG_API Eng::Light::getConstantAttenuation() {
	return m_constantAttenuation;
}
float ENG_API Eng::Light::getLinearAttenuation() {
	return m_linearAttenuation;
}
float ENG_API Eng::Light::getQuadraticAttenuation() {
	return m_quadraticAttenuation;
}
void ENG_API Eng::Light::setConstantAttenuation(float constantAttenuation) {
	m_constantAttenuation = constantAttenuation;
}
void ENG_API Eng::Light::setLinearAttenuation(float linearAttenuation) {
	m_linearAttenuation = linearAttenuation;
}
void ENG_API Eng::Light::setQuadraticAttenuation(float quadraticAttenuation) {
	m_quadraticAttenuation = quadraticAttenuation;
}

void ENG_API Eng::Light::setIntensity(float i)
{
	m_intensity = i;
}

void ENG_API Eng::Light::setColor(glm::vec3 color) {
	m_ambient = glm::vec4(color, 1.0f);
	m_diffuse = glm::vec4(color, 1.0f);
	m_specular = glm::vec4(color, 1.0f);
}

bool ENG_API Eng::Light::render(glm::mat4 matrix, void* ptr) {
	glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));

	glLightfv(m_lightNumber, GL_AMBIENT, glm::value_ptr(m_ambient));
	glLightfv(m_lightNumber, GL_DIFFUSE, glm::value_ptr(m_diffuse * m_intensity));
	glLightfv(m_lightNumber, GL_SPECULAR, glm::value_ptr(m_specular ));

	glLightfv(m_lightNumber, GL_CONSTANT_ATTENUATION, &m_constantAttenuation);
	glLightfv(m_lightNumber, GL_LINEAR_ATTENUATION, &m_linearAttenuation);
	glLightfv(m_lightNumber, GL_QUADRATIC_ATTENUATION, &m_quadraticAttenuation);

	glLightfv(m_lightNumber, GL_POSITION, glm::value_ptr(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f)));

	return true;
}