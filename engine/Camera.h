/**
 * @file	    Camera.h
 * @brief	This file defines the Camera class, which is used for managing the camera's 
 *          projection matrix and view transformations in the 3D scene.
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */
#pragma once

#include "Node.h"
#include <iostream>
#include <glm/glm.hpp>

class Camera :
    public Node
{
///////////
public:  //
///////////

    Camera();
    Camera(glm::mat4, glm::vec3);
    
    glm::mat4 getProjectionMatrix(void);
    void setProjectionMatrix(glm::mat4);
    void lookAt(void); //TODO da rivedere

///////////
private: //
///////////
    glm::mat4 m_projectMatrix;
    glm::vec3 m_upVector;
};