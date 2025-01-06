#include "engine.h" 

void ENG_API Eng::List::addEntry(std::shared_ptr<Node> root) {
    if (!root) return; // Handle nullptr case

    std::shared_ptr<Node> node = root->getChildAt(0); // Assume getChildAt returns a shared_ptr
    int children = root->getNumberOfChildren();

    for (int i = 1; i <= children; i++) {
        std::shared_ptr<Light> lightNode = std::dynamic_pointer_cast<Light>(node);

        if (lightNode) {
            if (lightNode->getLightNumber() <= GL_LIGHT7) {
                m_list.push_front(node); // Use shared_ptr
            }
        }
        else {
            m_list.push_back(node); // Use shared_ptr
        }

        if (node && node->getNumberOfChildren() > 0) {
            addEntry(node); // Recursive call with shared_ptr
        }

        node = root->getChildAt(i); // Get next child as shared_ptr
    }
}


void ENG_API Eng::List::popEntry() {
    m_list.pop_back();
}

bool ENG_API Eng::List::render(glm::mat4 cameraMatrix, void* ptr) {
    for (auto& node : m_list) { // Use range-based for loop for simplicity
        if (auto directionalLight = std::dynamic_pointer_cast<Eng::DirectionalLight>(node)) {
            directionalLight->render(cameraMatrix, ptr);
        }
        else if (auto pointLight = std::dynamic_pointer_cast<Eng::PointLight>(node)) {
            pointLight->render(cameraMatrix, ptr);
        }
        else if (auto spotLight = std::dynamic_pointer_cast<Eng::SpotLight>(node)) {
            spotLight->render(cameraMatrix, ptr);
        }
        else {
            node->render(cameraMatrix, ptr); // Fallback for generic Eng::Node
        }
    }
    return true;
}

void ENG_API Eng::List::clear()
{
    m_list.clear();
}

std::shared_ptr<Eng::Node> ENG_API Eng::List::getObject(int i) {
    if (i < 0 || i >= m_list.size())
        return nullptr;

    auto it = m_list.begin();
    std::advance(it, i); // Advance iterator to the i-th position
    return *it;
}

int ENG_API Eng::List::size() {
    if (m_list.size() > static_cast<size_t>(INT_MAX)) {
        throw std::overflow_error("Number of children exceeds unsigned int range");
    }
    return static_cast<int>(m_list.size());
}


std::shared_ptr<Eng::Node> ENG_API Eng::List::getObjectById(int id) {
    for (const auto& node : m_list) { // Use range-based for loop for clarity
        if (node && node->getID() == id) { // Check for nullptr before accessing
            return node;
        }
    }
    return nullptr; // Return nullptr if no match is found
}