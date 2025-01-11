/**
 * @file		Material.cpp
 * @brief		Implementation of the Material class for defining material properties in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#include "engine.h"
//

ENG_API Eng::Material::Material() : Eng::Object::Object{ "default_Material" },
m_emission{ glm::vec4{0.0f} }, m_ambient{ glm::vec4{0.0f} }, m_diffuse{ glm::vec4{0.0f} },
m_specular{ glm::vec4{0.0f} }, m_shininess{ 0.0f } {}
ENG_API Eng::Material::Material(const std::string name, glm::vec4 emission, glm::vec4 ambient, glm::vec4 diffuse, glm::vec4 specular, float shininess)
	: Eng::Object::Object{ name },
	m_emission{ emission }, m_ambient{ ambient }, m_diffuse{ diffuse },
	m_specular{ specular }, m_shininess{ shininess } {}

ENG_API Eng::Material::~Material() {}

glm::vec4 ENG_API Eng::Material::getEmission() {
	return m_emission;
}
glm::vec4 ENG_API Eng::Material::getAmbient() {
	return m_ambient;
}
glm::vec4 ENG_API Eng::Material::getDiffuse() {
	return m_diffuse;
}
glm::vec4 ENG_API Eng::Material::getSpecular() {
	return m_specular;
}
float ENG_API Eng::Material::getShininess() {
	return m_shininess;
}
Eng::Texture ENG_API* Eng::Material::getTexture() {
	return m_texture;
}

void ENG_API Eng::Material::setColor(glm::vec3 color) {
    m_ambient = glm::vec4(color, 1.0f);
    m_diffuse = glm::vec4(color, 1.0f);
    m_specular = glm::vec4(color, 1.0f);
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
void ENG_API Eng::Material::setTexture(Texture* texture) {
	m_texture = texture;
}

// Render the material
bool ENG_API Eng::Material::render(glm::mat4 matrix, void* ptr) {

	if (m_texture != nullptr)
		m_texture->render(matrix, ptr);
    
    glEnable(GL_BLEND);

	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, m_shininess);
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(m_ambient));
	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glm::value_ptr(m_emission));
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(m_diffuse));
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, glm::value_ptr(m_specular));
    return true;
}

void ENG_API Eng::Material::setAlpha(float value)
{
    alpha = value;
}

float ENG_API Eng::Material::getAlpha()
{
    return alpha;
}

void ENG_API Eng::Material::test() {
    // Create material using parameterized constructor
    glm::vec4 emission(1.0f, 0.5f, 0.2f, 1.0f);
    glm::vec4 ambient(0.1f, 0.2f, 0.3f, 1.0f);
    glm::vec4 diffuse(0.4f, 0.5f, 0.6f, 1.0f);
    glm::vec4 specular(0.7f, 0.8f, 0.9f, 1.0f);
    float shininess = 50.0f;

    Eng::Material material("TestMaterial", emission, ambient, diffuse, specular, shininess);

    // Verify initial properties
    assert(material.getName() == "TestMaterial");
    assert(material.getEmission() == emission);
    assert(material.getAmbient() == ambient);
    assert(material.getDiffuse() == diffuse);
    assert(material.getSpecular() == specular);
    assert(material.getShininess() == shininess);
    assert(material.getTexture() == nullptr);

    // Test setters and getters
    glm::vec4 newEmission(0.2f, 0.3f, 0.4f, 1.0f);
    glm::vec4 newAmbient(0.3f, 0.4f, 0.5f, 1.0f);
    glm::vec4 newDiffuse(0.5f, 0.6f, 0.7f, 1.0f);
    glm::vec4 newSpecular(0.6f, 0.7f, 0.8f, 1.0f);
    float newShininess = 25.0f;

    material.setEmission(newEmission);
    material.setAmbient(newAmbient);
    material.setDiffuse(newDiffuse);
    material.setSpecular(newSpecular);
    material.setShininess(newShininess);

    assert(material.getEmission() == newEmission);
    assert(material.getAmbient() == newAmbient);
    assert(material.getDiffuse() == newDiffuse);
    assert(material.getSpecular() == newSpecular);
    assert(material.getShininess() == newShininess);

    // Test texture assignment
    Eng::Texture mockTexture("MockTexture");
    material.setTexture(&mockTexture);
    assert(material.getTexture() == &mockTexture);

    // Test render
    glm::mat4 mockMatrix = glm::mat4(1.0f);
    void* mockData = nullptr;

    // Call render (assumes OpenGL context is set up)
    bool renderSuccess = material.render(mockMatrix, mockData);
    assert(renderSuccess);

    std::cout << "Material class tests passed!" << std::endl;
}