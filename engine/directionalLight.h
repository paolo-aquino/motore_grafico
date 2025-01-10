

#pragma once


class ENG_API DirectionalLight : public Eng::Light {

public: //

    DirectionalLight(const std::string name, const int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular);
    ~DirectionalLight();

    bool render(glm::mat4 transform, void* data) override;

    void setTransform(glm::mat4 transform) override;
};