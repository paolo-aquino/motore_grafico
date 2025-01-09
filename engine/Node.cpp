#include "engine.h"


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
