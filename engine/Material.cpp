#include "engine.h" 

ENG_API Eng::Material::Material() : Eng::Object::Object{"default_Material"},
	m_emission{ glm::vec4{0.0} }, m_ambient{ glm::vec4{0.0} }, m_diffuse{ glm::vec4{0.0} },
	m_specular{ glm::vec4{0.0} }, m_shininess{ 0.0 } {}
ENG_API Eng::Material::Material(const std::string name, glm::vec4 emission, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular, float shininess) 
	: Eng::Object::Object{ name },
	m_emission{ emission }, m_ambient{ ambient }, m_diffuse{ diffuse },
	m_specular{ specular }, m_shininess{ shininess } {}

ENG_API Eng::Material::~Material() {}

ENG_API glm::vec4 Eng::Material::getEmission() const {
	return m_emission;
}
ENG_API glm::vec4 Eng::Material::getAmbient() const {
	return m_ambient;
}
ENG_API glm::vec4 Eng::Material::getDiffuse() const {
	return m_diffuse;
}
ENG_API glm::vec4 Eng::Material::getSpecular() const {
	return m_specular;
}
ENG_API float Eng::Material::getShininess() const {
	return m_shininess;
}
ENG_API Eng::Texture* Eng::Material::getTexture() const {
	return m_texture;
}


ENG_API void Eng::Material::setEmission(glm::vec4 emission) {
	m_emission = emission;
}
ENG_API void Eng::Material::setAmbient(glm::vec4 ambient) {
	m_ambient = ambient;
}
ENG_API void Eng::Material::setDiffuse(glm::vec4 diffuse) {
	m_diffuse = diffuse;
}
ENG_API void Eng::Material::setSpecular(glm::vec4 specular) {
	m_specular = specular;
}
ENG_API void Eng::Material::setShininess(float shininess) {
	m_shininess = shininess;
}
ENG_API void Eng::Material::setTexture(Texture* texture) {
	m_texture = texture;
}

ENG_API bool Eng::Material::render(glm::mat4 matrix, void* data) {

	if (m_texture != nullptr)
		m_texture->render(matrix, data);

	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, m_shininess);
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(m_ambient));
	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glm::value_ptr(m_emission));
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(m_diffuse));
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, glm::value_ptr(m_specular));
	return true;
}
