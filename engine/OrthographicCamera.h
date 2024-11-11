#pragma once

#include "Camera.h"

class OrthographicCamera : public Camera {
public:
	OrthographicCamera(float left, float right, float bottom, float top, float nearClip, float farClip);
	glm::mat4 getProjectionMatrix() const override;

private:
	float left, right, bottom, top, nearClip, farClip;
};