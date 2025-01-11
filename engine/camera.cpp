/**
 * @file		Camera.cpp
 * @brief		Implementation of the Camera class for managing camera transformations and inverse matrices in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#include "engine.h"
//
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

void ENG_API Eng::Camera::test() {
    // Create a Camera instance
    Eng::Camera camera("TestCamera");

    // Verify the name
    assert(camera.getName() == "TestCamera");

    // Test initial transform
    glm::mat4 initialTransform = camera.getTransform();
    assert(initialTransform == glm::mat4(1.0f)); // Default transform should be identity matrix

    // Test setUserTransform
    camera.setUserTransform(1.0f, 2.0f, 3.0f, 45.0f, 30.0f, 60.0f);
    glm::mat4 userTransform = camera.getTransform();

    // Check if transform was set correctly
    glm::mat4 expectedTransform = glm::translate(glm::mat4(1.0f), glm::vec3(1.0f, 2.0f, 3.0f));
    expectedTransform = glm::rotate(expectedTransform, glm::radians(45.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    expectedTransform = glm::rotate(expectedTransform, glm::radians(30.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    expectedTransform = glm::rotate(expectedTransform, glm::radians(60.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    assert(userTransform == expectedTransform);

    // Test getInverseCameraMat
    glm::mat4 inverseCameraMat = camera.getInverseCameraMat();
    glm::mat4 expectedInverseMat = glm::inverse(expectedTransform);
    assert(inverseCameraMat == expectedInverseMat);

    std::cout << "Camera class tests passed!" << std::endl;
}