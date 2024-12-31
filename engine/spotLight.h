/** 
 * @file		
 * @brief	
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once
class ENG_API SpotLight : public Eng::Light
{
	///////////
public:  //
	///////////

	SpotLight(const std::string, const unsigned int, const glm::vec4, const glm::vec3, const float cutoff = 0.0f);
	~SpotLight(void);

	//getter
	glm::vec4 getPosition() const;
	glm::vec3 getDirection() const;
	float getCutOff() const;
	//setter
	void setPosition(float, float, float);
	void setDirection(float, float, float);
	void setCutOff(float);

	//render
	void render();

	///////////
private: //
	///////////

    glm::vec4 position;
    glm::vec3 direction;
    float cutoff; //between 0 - 90

};

