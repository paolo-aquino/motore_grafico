/**
 * @file		Light.h
 * @brief	This file defines the Light class, which represents a light source in a 3D
 *          scene.
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */
#pragma once

#include "Node.h"
#include <iostream>
#include <glm/glm.hpp>
class Light :
    public Node
{
///////////
public:  //
///////////

    Light();
    Light(glm::vec3, bool);

    glm::vec3 getColor(void);
    void setColor(glm::vec3);

    void toggleLight(void);
    bool isEnable(void);

///////////
private: //
///////////
    glm::vec3 m_color;
    bool m_enable;
};