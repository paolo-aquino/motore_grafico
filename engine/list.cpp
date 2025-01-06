#include "engine.h" 

void ENG_API Eng::List::addEntry(Node* root) {
    Node* node = root->getChildAt(0);

    int children = root->getNumberOfChildren();
    for (int i = 1; i <= children; i++) {
        Light* v;

        if ((v = dynamic_cast<Light*>(node))) {
            if (v->getLightNumber() <= GL_LIGHT7)
                m_list.push_front(node);
        } else {
            m_list.push_back(node);
        }

        if (node != NULL && node->getNumberOfChildren() > 0) {
            addEntry(node);
        }

        node = root->getChildAt(i);
    }
}

void ENG_API Eng::List::popEntry() {
    m_list.pop_back();
}

bool ENG_API Eng::List::render(glm::mat4 cameraMatrix, void* ptr) {
    std::list<Node*>::iterator it;

    //Render each list element
    for (it = m_list.begin(); it != m_list.end(); it++)
    {
        if (DirectionalLight* v = dynamic_cast<DirectionalLight*>(*it))
            v->render(cameraMatrix, ptr);
        if (PointLight* v = dynamic_cast<PointLight*>(*it))
            v->render(cameraMatrix, ptr);
        if (SpotLight* v = dynamic_cast<SpotLight*>(*it))
            v->render(cameraMatrix, ptr);
        else
            (*it)->render(cameraMatrix, ptr);
    }
    return true;
}

void ENG_API Eng::List::clear()
{
    std::list<Node*>::iterator it;
    //Render each list element
    for (it = m_list.begin(); it != m_list.end(); it++)
    {
        Light* v;
        if ((v = dynamic_cast<Light*>(*it)))
            delete (Light*)(*it);
        else
            delete (*it);
    }

    m_list.clear();
}

Eng::Node ENG_API* Eng::List::getObject(int i) {
    std::list<Node*>::iterator it;
    int counter = 0;
    //Render each list element
    for (it = m_list.begin(); it != m_list.end(); it++)
    {
        if (counter == i)
            return (*it);
        counter++;
    }
    return NULL;
}

int ENG_API Eng::List::size() {
    if (m_list.size() > static_cast<size_t>(INT_MAX)) {
        throw std::overflow_error("Number of children exceeds unsigned int range");
    }
    return static_cast<int>(m_list.size());
}


Eng::Node ENG_API* Eng::List::getObjectById(int id) {
    std::list<Node*>::iterator it;
    for (it = m_list.begin(); it != m_list.end(); it++)
    {
        if ((*it)->getID() == id)
            return (*it);
    }
    return NULL;
}