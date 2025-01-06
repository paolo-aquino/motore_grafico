/** 
 * @file	    Camera.h
 * @brief	This file defines the Camera class, which is used for managing the camera's 
 *          projection matrix and view transformations in the 3D scene.
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once

class ENG_API Camera : public Eng::Node
{
///////////
public:  //
///////////

    Camera(std::string name);
    Camera(){}
    ~Camera(void);

    glm::mat4 getInverseMatrix(void);
    void setUserLocalMatrix(float x, float y, float z, float rx, float ry, float rz);
};