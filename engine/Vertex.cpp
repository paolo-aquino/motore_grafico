#include "engine.h" 

ENG_API Eng::Vertex::Vertex(const glm::vec3 position, const glm::vec3 normal, const glm::vec2 textureCoordinates)
	: m_position{ position }, m_normal{ normal }, m_textureCoordinates{ textureCoordinates } {}
ENG_API Eng::Vertex::~Vertex() {}

const glm::vec3 ENG_API& Eng::Vertex::getPosition(void) const {
	return m_position;
}
void ENG_API Eng::Vertex::setPosition(const glm::vec3& position) {
	m_position = position;
}

const glm::vec3 ENG_API& Eng::Vertex::getNormal(void) const {
	return m_normal;
}
void ENG_API Eng::Vertex::setNormal(const glm::vec3& normal) {
	m_normal = normal;
}

const glm::vec2 ENG_API& Eng::Vertex::getTextureCoordinates(void) const {
	return m_textureCoordinates;
}
void ENG_API Eng::Vertex::setTextureCoordinates(const glm::vec2& textureCoordinates) {
	m_textureCoordinates = textureCoordinates;
}