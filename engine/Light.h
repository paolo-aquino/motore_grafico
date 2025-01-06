/** 
 * @file		Light.h
 * @brief	This file defines the Light class, which represents a light source in a 3D
 *          scene.
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once


class ENG_API Light : public Eng::Node
{
///////////
public:  //
///////////

	Light(const std::string name, const unsigned int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular);
	Light();
	~Light(void);

	unsigned int getLightNumber(void) const;

	glm::vec4 getPosition(void) const;
	void setPosition(glm::vec4);
	void setFinalPosition(void);

	float getConstantAttenuation(void) const;
	void setConstantAttenuation(float);
	
	float getLinearAttenuation(void) const;
	void setLinearAttenuation(float);

	float getQuadraticAttenuation(void) const;
	void setQuadraticAttenuation(float);

	void setIntensity(float);

	static unsigned int getNextLightNumber(void);

	virtual bool render(glm::mat4 matrix, void* data) override;

	virtual void setLocalMatrix(glm::mat4) override;

	static int test(void);

///////////
private: //
///////////

	static unsigned int nextNumber;
	unsigned int m_lightNumber;
	
	glm::vec4 m_ambient;
	glm::vec4 m_diffuse;
	glm::vec4 m_specular;
	glm::vec4 m_position;

    float m_constantAttenuation;
    float m_linearAttenuation;
    float m_quadraticAttenuation;
    float m_intensity;
};