/** 
 * @file
 * @brief
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once
class ENG_API DirectionalLight : public Eng::Light
{
public:
	DirectionalLight(const std::string, const unsigned int, const glm::vec4, const glm::vec4, const glm::vec4);
	~DirectionalLight();

	//render
	bool render(glm::mat4, void*) override;

	void setLocalMatrix(glm::mat4) override;
};
