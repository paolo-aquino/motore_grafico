#pragma once
#include "Object.h"
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
class Node :
    public Object
{
private:
    glm::mat4 localMatrix;
    Node *node;
    std::vector<Node*> children;
public:
    glm::mat4 getLocalMatrix(void);//TODO perche sei arrabiato ??
    void setLocalMatrix(glm::mat4);
    Node* getParent(void);
    void setParent(Node*);
    glm::mat4 getFinalMatrix(void);
    void addChild(Node*);
    Node* getChild(unsigned int); //TODO da capire, da confrontare con findById
    unsigned int getNumberOfChildren(void);
    void removeChild(unsigned int);
    Node* findByID(unsigned int);
    Node* findByName(std::string);

};

