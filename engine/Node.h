/**
 * @file		Node.h
 * @brief	This file defines the Node class, which represents a basic building block
 *          in a scene graph. It extends the Object class, allowing it to be part of
 *          a hierarchical structure of objects in the 3D scene.
 * 
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */
#pragma once

#include "Object.h"
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
class Node :
    public Object
{
///////////
public:  //
///////////

    Node();
    Node(glm::mat4, Node*);

    glm::mat4 getLocalMatrix(void);
    void setLocalMatrix(glm::mat4);

    Node* getParent(void);
    void setParent(Node*);

    glm::mat4 getFinalMatrix(void);

    void addChild(Node*);
    Node* getChildByIndex(unsigned int); //get child by index
    unsigned int getNumberOfChildren(void);
    void removeChildByIndex(unsigned int);
    bool removeChildByID(unsigned int, bool onCascade=false);

    Node* findByID(unsigned int);
    Node* findByName(std::string);

///////////
private: //
///////////	

    glm::mat4 m_localMatrix;
    Node *m_node;
    std::vector<Node*> m_children;
};