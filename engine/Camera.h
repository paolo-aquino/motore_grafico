#pragma once
#include "Node.h"
#include <iostream>
#include <glm/glm.hpp>
class Camera :
    public Node
{
private:
    glm::mat4 projectMatrix;
    glm::vec3 upVector;
public:
    glm::mat4 getProjectionMatrix(void);
    void setProjectionMatrix(glm::mat4);
    void lookAt(); //TODO da rivedere

};

