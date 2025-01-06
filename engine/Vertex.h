#pragma once 


class ENG_API Vertex
{

public:  

	Vertex(const glm::vec3 position = glm::vec3{ 0.0f }, const glm::vec3 normal = glm::vec3{ 0.0f },
		const glm::vec2 textureCoordinates = glm::vec2{ 0.0f });
	~Vertex(void);

	const glm::vec3& getPosition(void) const;
	void setPosition(const glm::vec3&);

	const glm::vec3& getNormal(void) const;
	void setNormal(const glm::vec3&);

	const glm::vec2& getTextureCoordinates(void) const;
	void setTextureCoordinates(const glm::vec2&);

private:

	glm::vec3 m_position;
	glm::vec3 m_normal;
	glm::vec2 m_textureCoordinates;
};


