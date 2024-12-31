/** 
 * @file
 * @brief
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once
class ENG_API PointLight : public Eng::Light
{
public:
	PointLight();
	PointLight(const float x, const float y, const float z);

	~PointLight();
	
	//getter
	glm::vec4 getPosition() const;
	float getCutOff() const;

	//setter
	void setPosition(float, float, float);

	//render
	void render();
private:
	glm::vec4 position;
	float cutoff; //180
};

