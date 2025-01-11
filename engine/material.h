/**
 * @file		Material.h
 * @brief		Declaration of the Material class for defining material properties in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#pragma once


class ENG_API Material : public Eng::Object {
    //////////
public: ///
    //////////


    Material();
    Material(const std::string name, glm::vec4 _emission, glm::vec4 _ambient, glm::vec4 _diffuse, glm::vec4 _specular, float _shininess);
    ~Material();


    void setShininess(float shininess);

    void setEmission(glm::vec4 emission);

    void setAmbient(glm::vec4 ambient);

    void setDiffuse(glm::vec4 diffuse);

    void setSpecular(glm::vec4 specular);

    void setTexture(Eng::Texture* texture);

    glm::vec4 getEmission();

    glm::vec4 getAmbient();

    glm::vec4 getDiffuse();

    glm::vec4 getSpecular();

    float getShininess();

    Eng::Texture* getTexture();

    void setColor(glm::vec3 color);

    virtual bool render(glm::mat4 transform, void* data) override;

    void setAlpha(float alpha);

    float getAlpha();

    static void test();


    ///////////
private: //
    ///////////
    float alpha;
    glm::vec4 m_emission;     
    glm::vec4 m_ambient;     
    glm::vec4 m_diffuse;   
    glm::vec4 m_specular;  
    float m_shininess;       
    Eng::Texture* m_texture;      
};
