#include "engine.h" 

ENG_API Eng::Vertex::Vertex(const glm::vec3& position, const glm::vec3& normal, const glm::vec2& textureCoordinates)
	: m_position{ position }, m_normal{ normal }, m_textureCoordinates{ textureCoordinates } {}
ENG_API Eng::Vertex::~Vertex() {}

ENG_API const glm::vec3& Eng::Vertex::getPosition(void) const {
	return m_position;
}
ENG_API void Eng::Vertex::setPosition(const glm::vec3& position) {
	m_position = position;
}

ENG_API const glm::vec3& Eng::Vertex::getNormal(void) const {
	return m_normal;
}
ENG_API void Eng::Vertex::setNormal(const glm::vec3& normal) {
	m_normal = normal;
}

ENG_API const glm::vec2& Eng::Vertex::getTextureCoordinates(void) const {
	return m_textureCoordinates;
}
ENG_API void Eng::Vertex::setTextureCoordinates(const glm::vec2& textureCoordinates) {
	m_textureCoordinates = textureCoordinates;
}
