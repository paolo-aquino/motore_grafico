/** 
 * @file		
 * @brief	
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once
class ENG_API SpotLight : public Eng::PointLight
{
public:
    SpotLight(const std::string name, const unsigned int lightNumber, const glm::vec4 ambient,
        const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff, const glm::vec3 direction);

    ~SpotLight() {};

    bool render(glm::mat4, void*) override;

private:
    glm::vec3 m_direction;
};
