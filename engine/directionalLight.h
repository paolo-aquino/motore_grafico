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
	DirectionalLight(const std::string name, const unsigned int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular);
	~DirectionalLight(void);

	//render
	bool render(glm::mat4 matrix, void* data) override;

	void setLocalMatrix(glm::mat4 matrix) override;
};
