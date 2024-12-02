/**
 * @file        Camera.cpp
 * @brief       Implementation of the Camera class, managing the camera's projection matrix
 *              and view transformations in the 3D scene.
 *
 * @author      Paolo Aquino
 * @author      Alex Petralli
 */

#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp> // For glm::lookAt

 // Constructor
Camera::Camera()
    : m_projectMatrix(glm::mat4(1.0f)),       
    m_upVector(glm::vec3(0.0f, 1.0f, 0.0f)) 
{}
Camera::Camera(glm::mat4 projectionMatrix, glm::vec3 upVector)
    : m_projectMatrix(projectionMatrix),
    m_upVector(upVector)
{}

// Getter and Setter
glm::mat4 Camera::getProjectionMatrix(void) {
    return m_projectMatrix;
}
void Camera::setProjectionMatrix(glm::mat4 projectionMatrix) {
    m_projectMatrix = projectionMatrix;
}

// LookAt method
void Camera::lookAt(void) {
    //TODO TO CHECK IF IS RIGHT
    glm::vec3 eye = glm::vec3(0.0f, 0.0f, 5.0f);   // Camera position
    glm::vec3 center = glm::vec3(0.0f, 0.0f, 0.0f); // Target position

    // Compute the view matrix using glm::lookAt
    glm::mat4 viewMatrix = glm::lookAt(eye, center, m_upVector);

    // Combine the projection and view matrices
    m_projectMatrix = m_projectMatrix * viewMatrix;

    // Debug print
    std::cout << "View Matrix:\n";
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            std::cout << viewMatrix[i][j] << " ";
        }
        std::cout << "\n";
    }
}