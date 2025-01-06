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

glm::mat4 ENG_API Eng::Camera::getInverseMatrix(void){
	return glm::inverse(getLocalMatrix());
}

void ENG_API Eng::Camera::setUserLocalMatrix(float x, float y, float z, float rx, float ry, float rz) {
	glm::mat4 local{ glm::translate(glm::mat4{1.0f}, glm::vec3{x, y, z}) };
	local = glm::rotate(local, glm::radians(rx), glm::vec3{ 1.0f, 0.0f, 0.0f });
	local = glm::rotate(local, glm::radians(ry), glm::vec3{ 0.0f, 1.0f, 0.0f });
	local = glm::rotate(local, glm::radians(rz), glm::vec3{ 0.0f, 0.0f, 1.0f });

	setLocalMatrix(local);
}