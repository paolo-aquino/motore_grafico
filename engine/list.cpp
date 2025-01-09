#include "engine.h"


void ENG_API Eng::List::addEntry(Node* root) {
    //don't get the root
    Node* node = root->getChildAt(0);

    int children = root->getNumberOfChildren();
    //insert nodes to list
    for (int i = 1; i <= children; i++) {
        //Add node
        Light* v;
        if ((v = dynamic_cast<Light*>(node))) {
            if (v->getLightNumber() <= GL_LIGHT7)
                m_objectsList.push_front(node);
        }
        else {
            m_objectsList.push_back(node);
        }
        //Add children of children
        if (node != NULL && node->getNumberOfChildren() > 0) {
            addEntry(node);
        }
        node = root->getChildAt(i);
    }
}

void ENG_API Eng::List::popEntry() {
    m_objectsList.pop_back();
}

bool ENG_API Eng::List::render(glm::mat4 cameraMatrix,void* ptr) {
    std::list<Node*>::iterator it;

    //Render each list element
    for (it = m_objectsList.begin(); it != m_objectsList.end(); it++)
    {
        if (DirectionalLight* v = dynamic_cast<DirectionalLight*>(*it))
            v->render(cameraMatrix,ptr);
        if (PointLight* v = dynamic_cast<PointLight*>(*it))
            v->render(cameraMatrix,ptr);
        if (SpotLight* v = dynamic_cast<SpotLight*>(*it))
            v->render(cameraMatrix,ptr);
        else
            (*it)->render(cameraMatrix,ptr);
    }
    return true;
}

void ENG_API Eng::List::clear()
{
    std::list<Node*>::iterator it;
    //Render each list element
    for (it = m_objectsList.begin(); it != m_objectsList.end(); it++)
    {
        Light* v;
        if ((v = dynamic_cast<Light*>(*it)))
            delete (Light*)(*it);
        else
            delete (*it);
    }

    m_objectsList.clear();
}

Eng::Node ENG_API* Eng::List::getObject(int i) {
    std::list<Node*>::iterator it;
    int counter = 0;
    //Render each list element
    for (it = m_objectsList.begin(); it != m_objectsList.end(); it++)
    {
        if (counter == i)
            return (*it);
        counter++;
    }
    return NULL;
}

int ENG_API Eng::List::size() {
    return m_objectsList.size();
}

Eng::Node ENG_API* Eng::List::removeNodeByID(int ID)
{
    std::list<Node*>::iterator it;
    for (it = m_objectsList.begin(); it != m_objectsList.end(); ++it) {
        if ((*it)->getId() == ID) {
            Node* foundNode = *it;
            m_objectsList.erase(it);  // Remove the node from the list
            return foundNode;         // Return the found node
        }
    }
    return nullptr; // Return nullptr if no node with the given ID is found

}

void ENG_API Eng::List::addNode(Node* node) {
    m_objectsList.push_back(node);

    int children = node->getNumberOfChildren();
    //insert nodes to list
    for (int i = 1; i <= children; i++) {
        //Add node
        Light* v;
        if ((v = dynamic_cast<Light*>(node))) {
            if (v->getLightNumber() <= GL_LIGHT7)
                m_objectsList.push_front(node);
        }
        else {
            m_objectsList.push_back(node);
        }
        //Add children of children
        if (node != NULL && node->getNumberOfChildren() > 0) {
            addEntry(node);
        }
        node = node->getChildAt(i);
    }
}

Eng::Node ENG_API* Eng::List::getObjectById(int id) {
	std::list<Node*>::iterator it;
    for (it = m_objectsList.begin(); it != m_objectsList.end(); it++)
    {
		if ((*it)->getId() == id)
			return (*it);
	}
	return NULL;
}

Eng::Node ENG_API* Eng::List::getObjectByName(std::string name) {
    std::list<Eng::Node*>::iterator it;
    for (it = m_objectsList.begin(); it != m_objectsList.end(); it++)
    {
        if ((*it)->getName() == name)
            return (*it);
    }
    return NULL;
}