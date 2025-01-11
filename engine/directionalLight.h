/**
 * @file		DirectionalLight.h
 * @brief		Declaration of the DirectionalLight class for managing directional light properties and transformations.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#pragma once


class ENG_API DirectionalLight : public Eng::Light {

public: //

    DirectionalLight(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular);
    ~DirectionalLight();

    bool render(glm::mat4 transform, void* data) override;

    void setTransform(glm::mat4 transform) override;

    static void test();
};