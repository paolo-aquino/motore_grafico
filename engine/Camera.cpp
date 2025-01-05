/** 
 * @file        Camera.cpp
 * @brief       Implementation of the Camera class, managing the camera's projection matrix
 *              and view transformations in the 3D scene.
 *
 * @author      Paolo Aquino
 * @author      Alex Petralli
 */

#include "engine.h"

ENG_API Eng::Camera::Camera(std::string name) : Eng::Node::Node{ name } {}
ENG_API Eng::Camera::~Camera(void) {}

ENG_API glm::mat4 Eng::Camera::getProjectionMatrix(void) const {
	return glm::inverse(getLocalMatrix());
}

ENG_API glm::mat4 Eng::Camera::getViewMatrix(void) const {
	return glm::inverse(getFinalMatrix());
}
ENG_API glm::mat4 Eng::Camera::lookAt(const glm::vec3& center, const glm::vec3& up) const {
	glm::vec3 eye{ glm::vec3{getFinalMatrix()[3]} };
	return glm::lookAt(eye, center, up);
}

ENG_API glm::mat4 Eng::Camera::getInverseMatrix(void) const {
	return glm::inverse(getLocalMatrix());
}
ENG_API void Eng::Camera::setUserLocalMatrix(float x, float y, float z, float rx, float ry, float rz) {
	glm::mat4 local{ glm::translate(glm::mat4{1.0f}, glm::vec3{x, y, z}) };
	local = glm::rotate(local, glm::radians(rx), glm::vec3{ 1.0f, 0.0f, 0.0f });
	local = glm::rotate(local, glm::radians(ry), glm::vec3{ 0.0f, 1.0f, 0.0f });
	local = glm::rotate(local, glm::radians(rz), glm::vec3{ 0.0f, 0.0f, 1.0f });

	setLocalMatrix(local);
}
