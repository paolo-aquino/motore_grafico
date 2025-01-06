/** 
 * @file		node.h
 * @brief	This file defines the Node class, which represents a basic building block
 *          in a scene graph. It extends the Object class, allowing it to be part of
 *          a hierarchical structure of objects in the 3D scene.
 * 
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once


class ENG_API Node : public Eng::Object
{
///////////
public:  //
///////////

    Node(std::string);
    Node() {}
    ~Node();

    Node* getParent(void) const;
    void setParent(Node*);

    glm::mat4 getLocalMatrix(void) const;
    virtual void setLocalMatrix(glm::mat4);

    bool addChild(Node*);
    bool removeChild(Node*);
    Node* getChildAt(unsigned int) const;
    std::vector<Node*> getChildren(void) const;
    unsigned int getNumberOfChildren(void) const;

    glm::vec3 getWorldPosition(void) const;
    virtual void setWorldPosition(glm::vec3);

    float getScale(void) const;
    void setScale(float);

    glm::mat4 getFinalMatrix(void) const;
    virtual bool render(glm::mat4 matrix, void* data) override;

    static int test();

///////////
private: //
///////////	
    
    Node *m_parent;
    glm::mat4 m_localMatrix;
    std::vector<Node*> m_children;
    float m_scale;
};
