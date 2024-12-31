/**
 * @file		
 * @brief	
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once
class ENG_API SpotLights : public Eng::Light
{
	///////////
public:  //
	///////////

	Light(const std::string, const unsigned int, const glm::vec4, const glm::vec4, const glm::vec4);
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

	virtual bool render() override;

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

