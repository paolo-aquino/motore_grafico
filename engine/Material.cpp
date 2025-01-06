#include "engine.h" 

ENG_API Eng::Material::Material() : Eng::Object::Object{"default_Material"},
	m_emission{ glm::vec4{0.0f} }, m_ambient{ glm::vec4{0.0f} }, m_diffuse{ glm::vec4{0.0f} },
	m_specular{ glm::vec4{0.0f} }, m_shininess{ 0.0f } {}
ENG_API Eng::Material::Material(const std::string name, glm::vec4 emission, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular, float shininess) 
	: Eng::Object::Object{ name },
	m_emission{ emission }, m_ambient{ ambient }, m_diffuse{ diffuse },
	m_specular{ specular }, m_shininess{ shininess } {}

ENG_API Eng::Material::~Material() {}

glm::vec4 ENG_API Eng::Material::getEmission() const {
	return m_emission;
}
glm::vec4 ENG_API Eng::Material::getAmbient() const {
	return m_ambient;
}
glm::vec4 ENG_API Eng::Material::getDiffuse() const {
	return m_diffuse;
}
glm::vec4 ENG_API Eng::Material::getSpecular() const {
	return m_specular;
}
float ENG_API Eng::Material::getShininess() const {
	return m_shininess;
}
std::shared_ptr<Eng::Texture> ENG_API Eng::Material::getTexture() const {
	return m_texture;
}

void ENG_API Eng::Material::setEmission(glm::vec4 emission) {
	m_emission = emission;
}
void ENG_API Eng::Material::setAmbient(glm::vec4 ambient) {
	m_ambient = ambient;
}
void ENG_API Eng::Material::setDiffuse(glm::vec4 diffuse) {
	m_diffuse = diffuse;
}
void ENG_API Eng::Material::setSpecular(glm::vec4 specular) {
	m_specular = specular;
}
void ENG_API Eng::Material::setShininess(float shininess) {
	m_shininess = shininess;
}
void ENG_API Eng::Material::setTexture(std::shared_ptr<Eng::Texture> texture) {
	m_texture = texture;
}

bool ENG_API Eng::Material::render(glm::mat4 matrix, void* data) {

	if (m_texture != nullptr)
		m_texture->render(matrix, data);

	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, m_shininess);
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(m_ambient));
	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glm::value_ptr(m_emission));
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(m_diffuse));
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, glm::value_ptr(m_specular));
	return true;
}