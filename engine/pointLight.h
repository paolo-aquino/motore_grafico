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
	PointLight(float x, float y, float z, float cutoff = 180.0f);
	PointLight(glm::vec3 position, float cutoff = 180.0f);

	~PointLight();

	glm::vec4 getPosition() const;
	float getCutOff() const;

	void setPosition(float, float, float);
	void setCutOff(float);
	void render();
private:
	glm::vec3 position{ 0.0f, 0.0f, 0.0f };
	float cutoff{180.0f};
};

