/**
 * @file		Node.cpp
 * @brief		Implementation of the Node class for managing hierarchical structures, transformations, and relationships in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#include "engine.h"
//

ENG_API Eng::Node::Node(std::string name) : Eng::Object::Object{ name }, m_parent{ nullptr }, m_transform{ glm::mat4{ 1.0f } }, m_scale{ 1.0f } {}

ENG_API Eng::Node::~Node() {}


bool ENG_API Eng::Node::addChild(Node* nodeToAdd) {
	nodeToAdd->setParent(this);
	m_children.push_back(nodeToAdd);
	return true;
}


bool ENG_API Eng::Node::removeChild(Node* nodeToRemove) {
	auto child = std::find(m_children.begin(), m_children.end(), nodeToRemove);
	if (child != m_children.end()) {
		// Delete the node before erasing it from the vector
		// delete *child;

		// Erase the node from the vector
		m_children.erase(child);
		return true;
	}
	return false;
}


std::vector<Eng::Node*> ENG_API Eng::Node::getChildren() {
	return m_children;
}


void ENG_API Eng::Node::setChildren(std::vector<Node*> newChildren) {
	m_children = newChildren;
}


Eng::Node ENG_API* Eng::Node::getParent() {
	return m_parent;
}


void ENG_API Eng::Node::setParent(Node* newParent) {
	m_parent = newParent;
}



bool ENG_API Eng::Node::render(glm::mat4 mat, void* attr) {
	return false;
}
void ENG_API Eng::Node::setScale(float scale)
{
	m_scale = scale;
}

float ENG_API Eng::Node::getScale() const
{
	return m_scale;
}


glm::mat4 ENG_API Eng::Node::getTransform() const
{
	return m_transform;
}


void ENG_API Eng::Node::setTransform(glm::mat4 transform)
{
	Eng::Node::m_transform = transform;
}

glm::mat4 ENG_API Eng::Node::getFinalMatrix() const {

	Eng::Node* par = m_parent;
	std::vector<Eng::Node*> parents;
	while (par != nullptr) {
		parents.push_back(par);
		par = par->getParent();
	}

	glm::mat4 m = glm::mat4(1.0f);
	for (int i = parents.size() - 1; i >= 0; i--) {
		par = parents.at(i);
		m *= par->getTransform();
	}
	m *= m_transform;

	return m;
}


glm::vec3 ENG_API Eng::Node::getWorldPosition() const {
	return glm::vec3(getFinalMatrix()[3]);
}


void ENG_API Eng::Node::setWorldPosition(glm::vec3 position) {
	m_transform[3] = glm::vec4(position, 1.0f);
}


unsigned int ENG_API Eng::Node::getNumberOfChildren() {
	return getChildren().size();
}

Eng::Node ENG_API* Eng::Node::getChildAt(int index) {
	if (m_children.empty() || index >= (int)m_children.size())
		return nullptr;

	return m_children.at(index);
}



void ENG_API Eng::Node::test() {
	// Create nodes for testing
	Eng::Node parentNode("Parent");
	Eng::Node childNode1("Child1");
	Eng::Node childNode2("Child2");

	// Test adding children
	assert(parentNode.addChild(&childNode1));
	assert(parentNode.addChild(&childNode2));
	assert(parentNode.getNumberOfChildren() == 2);
	assert(parentNode.getChildAt(0) == &childNode1);
	assert(parentNode.getChildAt(1) == &childNode2);

	// Test parent-child relationship
	assert(childNode1.getParent() == &parentNode);
	assert(childNode2.getParent() == &parentNode);

	// Test removing a child
	assert(parentNode.removeChild(&childNode1));
	assert(parentNode.getNumberOfChildren() == 1);
	assert(parentNode.getChildAt(0) == &childNode2);

	// Test transformations
	glm::mat4 newTransform = glm::translate(glm::mat4(1.0f), glm::vec3(1.0f, 2.0f, 3.0f));
	parentNode.setTransform(newTransform);
	assert(parentNode.getTransform() == newTransform);

	// Test scale
	parentNode.setScale(2.0f);
	assert(parentNode.getScale() == 2.0f);

	// Test final matrix computation
	glm::mat4 childTransform = glm::scale(glm::mat4(1.0f), glm::vec3(0.5f));
	childNode2.setTransform(childTransform);
	glm::mat4 expectedFinalMatrix = newTransform * childTransform;
	assert(childNode2.getFinalMatrix() == expectedFinalMatrix);

	// Test world position
	glm::vec3 worldPosition = glm::vec3(10.0f, 5.0f, -3.0f);
	childNode2.setWorldPosition(worldPosition);

	std::cout << "Node class tests passed!" << std::endl;
}