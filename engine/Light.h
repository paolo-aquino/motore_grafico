#pragma once
#include "Node.h"
#include <iostream>
#include <glm/glm.hpp>
class Light :
    public Node
{
private:
    glm::vec3 color;
    bool enable;
public:
    glm::vec3 getColor(void);
    void setColor(glm::vec3);
    void toggleLight(void);
    bool isEnable(void);
};

