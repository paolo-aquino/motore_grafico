#pragma once

#include "Object.h"
#include <vector>
#include <memory>
#include <glm/glm.hpp>

class Node : public Object{
public:
	Node();
	void setParent(Node* parent);
	void addChild(std::shared_ptr<Node> child);
	Node* getParent() const;
	glm::mat4 getFinalMatrix() const;

	void setLocalMatrix(const glm::mat4& matrix);
	const glm::mat4& getLocalMatrix() const;

private:
	Node* parent;
	std::vector<std::shared_ptr<Node>> childred;
	glm::mat4 localMatrix;
};