#pragma once

#include "Camera.h"

class PerspectiveCamera : public Camera {
public:
	PerspectiveCamera(float fov, float aspect, float nearClip, float farClip);
	glm::mat4 getProjectionMatrix() const override;

private:
	float fov, aspect, nearClip, farClip;
};
