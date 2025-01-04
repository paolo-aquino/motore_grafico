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

    Camera(std::string);
    virtual ~Camera(void);
    
    virtual glm::mat4 getProjectionMatrix(void) const = 0;
    
    glm::mat4 getViewMatrix(void) const;
    glm::mat4 lookAt(const glm::vec3&, const glm::vec3& = glm::vec3{0,1,0}) const;

    glm::mat4 getInverseMatrix(void) const;
    void setUserLocalMatrix(float, float, float, float, float, float);
};
