#pragma once
#include "Node.h"

class Camera : public Node {
public:
	virtual glm::mat4 getProjectionMatrix() const = 0;
	glm::mat4 getViewMatrix() const;

	void lookAt(const glm::vec3& target);

protected:
	const glm::vec3 up{ glm::vec3(0,1,0) };
};