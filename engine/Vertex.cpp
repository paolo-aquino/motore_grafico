#include "engine.h"
//

ENG_API Eng::Vertex::Vertex(const glm::vec3 position, const glm::vec3 normal, const glm::vec2 textureCoordinates)
	: m_position{ position }, m_normal{ normal }, m_textureCoordinates{ textureCoordinates } {
}
ENG_API Eng::Vertex::~Vertex() {}


glm::vec3 ENG_API Eng::Vertex::getPosition() {
	return m_position;
}

glm::vec3 ENG_API Eng::Vertex::getNormal() {
	return m_normal;
}

glm::vec2 ENG_API Eng::Vertex::getTextureCoordinates() {
	return m_textureCoordinates;
}

void ENG_API Eng::Vertex::setTextureCoordinates(glm::vec2 textCoord) {
	m_textureCoordinates = textCoord;
}