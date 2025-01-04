#pragma once 

class ENG_API Material : public Eng::Object
{
public:

	Material();
	Material(const std::string, glm::vec4, glm::vec4, glm::vec4, glm::vec4, float);
	~Material();

	float getShininess(void) const;
	void setShininess(float);
	
	glm::vec4 getEmission(void) const;
	void setEmission(glm::vec4);

	glm::vec4 getAmbient(void) const;
	void setAmbient(glm::vec4);

	glm::vec4 getDiffuse(void) const;
	void setDiffuse(glm::vec4);

	glm::vec4 getSpecular(void) const;
	void setSpecular(glm::vec4);

	Eng::Texture* getTexture(void) const;
	void setTexture(Eng::Texture*);

	virtual bool render(glm::mat4, void*) override;

	static int test();

private:

	glm::vec4 m_emission;
	glm::vec4 m_ambient;
	glm::vec4 m_diffuse;
	glm::vec4 m_specular;
	float m_shininess;

	Eng::Texture* m_texture;
};
