

#include "engine.h"

ENG_API Eng::Camera::Camera(std::string name) : Eng::Node::Node{ name } {}
ENG_API Eng::Camera::~Camera(void) {}


glm::mat4 ENG_API Eng::Camera::getInverseCameraMat() {
	return glm::inverse(getTransform());
}

void ENG_API Eng::Camera::setUserTransform(float x, float y, float z, float rx, float ry, float rz)
{
	glm::mat4 t = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, z));
	t = glm::rotate(t, glm::radians(rx), glm::vec3(1.0f, 0.0f, 0.0f));
	t = glm::rotate(t, glm::radians(ry), glm::vec3(0.0f, 1.0f, 0.0f));
	t = glm::rotate(t, glm::radians(rz), glm::vec3(0.0f, 0.0f, 1.0f));
	setTransform(t);
}