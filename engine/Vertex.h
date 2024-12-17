#pragma once
// GLM:   
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Vertex
{
public:  
	float x;
	float y;
	float z;
	glm::vec3 normalVector{ glm::vec3(0.0f, 0.0f, 0.0f) };
};

