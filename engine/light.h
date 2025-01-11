/**
 * @file		Light.h
 * @brief		Declaration of the Light class for managing light properties, attenuation, and transformations.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#pragma once

class ENG_API Light : public Eng::Node
{
public://

    Light(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular);
    ~Light();

    int getLightNumber();
    void setPosition();
    void setPosition(glm::vec3 pos);
    glm::vec3 getPosition();
    float getConstantAttenuation();
    float getLinearAttenuation();
    float getQuadraticAttenuation();
    void setConstantAttenuation(float constantAttenuation);
    void setLinearAttenuation(float linearAttenuation);
    void setQuadraticAttenuation(float quadraticAttenuation);
    void setIntensity(float intensity);
    virtual bool render(glm::mat4 transform, void* data) override;
    virtual void setTransform(glm::mat4 transform) override;

    void setColor(glm::vec3 color);

    static void test();

    static int getNextLightNumber();
    

private:
    static int nextNumber;  
    int m_lightNumber;        

    glm::vec4 m_ambient;      
    glm::vec4 m_diffuse;      
    glm::vec4 m_specular;    
    glm::vec3 m_position;  

    float m_constantAttenuation;
    float m_linearAttenuation;
    float m_quadraticAttenuation;
    float m_intensity;
};