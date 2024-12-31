#include "engine.h" 


ENG_API Eng::Node::Node(std::string name) : Eng::Object::Object{ name }, m_parent{ nullptr }, m_localMatrix{ glm::mat4{ 1.0f } }, m_scale{ 1.0f } {}
ENG_API Eng::Node::~Node() {}

ENG_API Eng::Node* Eng::Node::getParent(void) const {
    return m_parent;
}
ENG_API void Eng::Node::setParent(Eng::Node* parent) {
    m_parent = parent;
}

ENG_API glm::mat4 Eng::Node::getLocalMatrix(void) const {
    return m_localMatrix;
}
ENG_API void Eng::Node::setLocalMatrix(glm::mat4 localMatrix) {
    m_localMatrix = localMatrix;
}

ENG_API bool Eng::Node::addChild(Eng::Node* child) {
    if (!child)
        return false;
    
    child->setParent(this);
    m_children.push_back(child);
    
    return true;
}
ENG_API bool Eng::Node::removeChild(Eng::Node* child) {
    auto found = std::find(m_children.begin(), m_children.end(), child);

    if ( found != m_children.end() ) {
        m_children.erase(found);
        return true;
    }

    return false;
}
ENG_API Eng::Node* Eng::Node::getChildAt(unsigned int index) const {
    if (m_children.empty() || index >= m_children.size())
        return nullptr;

    return m_children.at(index);
}
ENG_API std::vector<Eng::Node*> Eng::Node::getChildren(void) const {
    return m_children;
}
ENG_API unsigned int Eng::Node::getNumberOfChildren(void) const {
    return m_children.size();
}

ENG_API glm::vec3 Eng::Node::getWorldPosition(void) const {
    return glm::vec3(getFinalMatrix()[3]);
}
ENG_API void Eng::Node::setWorldPosition(glm::vec3 position) {
    m_localMatrix[3] = glm::vec4{ position, 1.0f };
}

ENG_API float Eng::Node::getScale(void) const {
    return m_scale;
}
ENG_API void Eng::Node::setScale(float scale) {
    m_scale = scale;
}

ENG_API glm::mat4 Eng::Node::getFinalMatrix(void) const {
    if (m_parent) {
        return m_parent->getFinalMatrix() * m_localMatrix;
    }

    return m_localMatrix;
}
ENG_API bool Eng::Node::render(glm::mat4 matrix, void* data) {
    return false;
}