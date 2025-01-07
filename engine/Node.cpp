#include "engine.h" 


ENG_API Eng::Node::Node(std::string name) : Eng::Object::Object{ name }, m_parent{ nullptr }, m_localMatrix{ glm::mat4{ 1.0f } }, m_scale{ 1.0f } {}
ENG_API Eng::Node::~Node() {}

Eng::Node ENG_API* Eng::Node::getParent(void) const {
    return m_parent;
}
void ENG_API Eng::Node::setParent(Eng::Node* parent) {
    m_parent = parent;
}

void ENG_API Eng::Node::setParent(std::shared_ptr<Eng::Node> parent) {
    m_parent = parent.get();
}

glm::mat4 ENG_API Eng::Node::getLocalMatrix(void) const {
    return m_localMatrix;
}
void ENG_API Eng::Node::setLocalMatrix(glm::mat4 localMatrix) {
    m_localMatrix = localMatrix;
}

bool ENG_API Eng::Node::addChild(std::shared_ptr<Eng::Node> child) {
    if (!child)
        return false;
    
    child->setParent(this);
    m_children.push_back(child);
    
    return true;
}

bool ENG_API Eng::Node::addChild(Eng::Node* childToAdd) {
    if (!childToAdd)
        return false;

    // Wrap the raw pointer with a shared pointer if it's not already managed
    std::shared_ptr<Eng::Node> child(childToAdd);

    child->setParent(this);
    m_children.push_back(child);

    return true;
}

bool ENG_API Eng::Node::removeChild(std::shared_ptr<Eng::Node> child) {
    auto found = std::find(m_children.begin(), m_children.end(), child);

    if ( found != m_children.end() ) {
        m_children.erase(found);
        return true;
    }

    return false;
}
std::shared_ptr<Eng::Node> ENG_API Eng::Node::getChildAt(unsigned int index) const {
    if (m_children.empty() || index >= m_children.size())
        return nullptr;

    return m_children.at(index);
}
std::vector<std::shared_ptr<Eng::Node>> ENG_API Eng::Node::getChildren(void) const {
    return m_children;
}

unsigned int ENG_API Eng::Node::getNumberOfChildren(void) const {
    if (m_children.size() > static_cast<size_t>(UINT_MAX)) {
        throw std::overflow_error("Number of children exceeds unsigned int range");
    }
    return static_cast<unsigned int>(m_children.size());
}


glm::vec3 ENG_API Eng::Node::getWorldPosition(void) const {
    return glm::vec3(getFinalMatrix()[3]);
}
void ENG_API Eng::Node::setWorldPosition(glm::vec3 position) {
    m_localMatrix[3] = glm::vec4{ position, 1.0f };
}

float ENG_API Eng::Node::getScale(void) const {
    return m_scale;
}
void ENG_API Eng::Node::setScale(float scale) {
    m_scale = scale;
}

glm::mat4 ENG_API Eng::Node::getFinalMatrix(void) const {
    if (m_parent) {
        return m_parent->getFinalMatrix() * m_localMatrix;
    }

    return m_localMatrix;
}

bool ENG_API Eng::Node::render(glm::mat4 mat, void* attr) {
    return false;
}