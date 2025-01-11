/**
 * @file		PointLight.h
 * @brief		Declaration of the PointLight class for managing point light properties, cutoff, and rendering.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once

class ENG_API PointLight : public Eng::Light {

public://

    PointLight(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff = 180.0f);
    ~PointLight() {};
    virtual bool render(glm::mat4 transform, void* data) override;
    virtual void setCutoff(float cutoff);
    
    static void test();

private:

    float m_cutOff;
};
