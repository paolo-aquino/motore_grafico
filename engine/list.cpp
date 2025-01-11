/**
 * @file		EngList.cpp
 * @brief		Implementation of the List class for managing graphics engine nodes.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#include "engine.h"
//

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

bool ENG_API Eng::List::render(glm::mat4 cameraMatrix, void* ptr) {
    std::list<Node*>::iterator it;

    //Render each list element
    for (it = m_objectsList.begin(); it != m_objectsList.end(); it++)
    {
        if (DirectionalLight* v = dynamic_cast<DirectionalLight*>(*it))
            v->render(cameraMatrix, ptr);
        if (PointLight* v = dynamic_cast<PointLight*>(*it))
            v->render(cameraMatrix, ptr);
        if (SpotLight* v = dynamic_cast<SpotLight*>(*it))
            v->render(cameraMatrix, ptr);
        else {

            if (auto mesh = dynamic_cast<Mesh*>(*it)) {
                auto material = mesh->getMaterial();
                // Handle transparency for Transparent objects

                //if ((material->getAmbient()[3] < 1.0f)) {
            if ((material->getAmbient()[3] < 1.0f) || (material->getDiffuse()[3] < 1.0f) || (material->getSpecular()[3] < 1.0f)) {
                    //std::cout << mesh->getName() << std::endl;
                    //glm::vec4 color = glm::vec4(material->getAmbient());
                    //color[3] = 0.8;
                    //material->setAmbient(color);
                    //material->setDiffuse(color);
                    //material->setSpecular(color);

                    glDepthMask(GL_FALSE);
                    glEnable(GL_BLEND);
                    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                }
                else {
                    glDepthMask(GL_TRUE);
                    glDisable(GL_BLEND);
                    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                }
            }

            (*it)->render(cameraMatrix, ptr);
        }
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

void ENG_API Eng::List::test() {
    // Create a List instance
    Eng::List list;

    // Create mock Node objects (dynamically allocated)
    Eng::Node* node1 = new Eng::Node("Node1");
    Eng::Node* node2 = new Eng::Node("Node2");
    Eng::Node* node3 = new Eng::Node("Node3");

    // Add nodes to the list
    std::cout << "Adding nodes to the list..." << std::endl;
    list.addNode(node1);
    list.addNode(node2);
    list.addNode(node3);

    // Verify the size of the list
    std::cout << "Verifying the size of the list: Expected 3, Actual " << list.size() << std::endl;
    assert(list.size() == 3);

    // Verify the added nodes are accessible
    std::cout << "Verifying the nodes are accessible by ID..." << std::endl;
    assert(list.getObjectById(node1->getId()) == node1);
    assert(list.getObjectById(node2->getId()) == node2);
    assert(list.getObjectById(node3->getId()) == node3);

    // Test removal by ID
    std::cout << "Removing Node2 by ID and verifying..." << std::endl;
    Eng::Node* removedNode = list.removeNodeByID(node2->getId());
    assert(removedNode == node2);
    assert(list.size() == 2);

    // Test accessing nodes by name
    std::cout << "Verifying node access by name..." << std::endl;
    assert(list.getObjectByName("Node1") == node1);
    assert(list.getObjectByName("Node2") == nullptr); // Node2 was removed
    assert(list.getObjectByName("Node3") == node3);

    // Clear the list and verify
    std::cout << "Clearing the list and verifying size..." << std::endl;
    list.clear();
    assert(list.size() == 0);

    // Cleanup dynamically allocated nodes (if not deleted by list)
    delete node2; // Already removed from the list, so manually delete it

    std::cout << "List class tests passed!" << std::endl;
}
