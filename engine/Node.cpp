#include "Node.h"

//Constructors
Node::Node() : Object(), m_localMatrix(glm::mat4(1.0f)), m_node(nullptr) {}
Node::Node(glm::mat4 localMatrix, Node* parent)
    : Object(), m_localMatrix(localMatrix), m_node(parent) {}

//Getter and Setter
glm::mat4 Node::getLocalMatrix(void) {
    return m_localMatrix;
}

void Node::setLocalMatrix(glm::mat4 localMatrix) {
    m_localMatrix = localMatrix;
}

Node* Node::getParent(void) {
    return m_node;
}

void Node::setParent(Node* parent) {
    m_node = parent;
}

glm::mat4 Node::getFinalMatrix(void) {
    if (m_node) {
        // Combine the parent's final matrix with the local matrix
        return m_node->getFinalMatrix() * m_localMatrix;
    }
    return m_localMatrix;
}

//Cildren Node
void Node::addChild(Node* child) {
    if (child) {
        child->setParent(this);
        m_children.push_back(child);
    }
}

Node* Node::getChildByIndex(unsigned int index) {
    if (index < m_children.size()) {
        return m_children.at(index);
    }
    return nullptr;
}

unsigned int Node::getNumberOfChildren(void) {
    return m_children.size();
}

void Node::removeChildByIndex(unsigned int index) {
    if (index < m_children.size()) {
        Node* child = m_children.at(index);
        m_children.erase(m_children.begin() + index);
        delete child;
    }
}

bool Node::removeChildByID(unsigned int id, bool onCascade=false) {
    for (unsigned int i = 0; i < m_children.size(); ++i) {
        Node* child = m_children.at(i);
        if (child->getID() == id) {
            m_children.erase(m_children.begin() + i);
            delete child;
            return true;
        }
        else if (onCascade) {
            child->removeChildByID(id, true);
        }
    }
    return false;
}

Node* Node::findByID(unsigned int id) {
    if (getID() == id) {
        return this;
    }
    for (Node* child : m_children) {
        Node* result = child->findByID(id);
        if (result) {
            return result;
        }
    }
    return nullptr;
}

Node* findByName(std::string) {

}

