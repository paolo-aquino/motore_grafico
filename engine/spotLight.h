/**
 * @file		SpotLight.h
 * @brief		Declaration of the SpotLight class for managing spotlight properties, including direction and rendering.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#pragma once

class ENG_API SpotLight : public Eng::PointLight {

public://

    SpotLight(const std::string name, const int lightNumber, const glm::vec4 ambient,
        const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff, const glm::vec3 direction);


    ~SpotLight() {};

    bool render(glm::mat4 transform, void* data) override;

    static void test();

private:

    glm::vec3 m_direction;
};