 /** 
  * @file		Object.h
  * @brief	This file defines the Scene class, which serves as a container for the list
  *          of all objects and scene-related settings.
  *
  * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
  * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
  */

#pragma once

class ENG_API Scene
{
public:
    Scene(Eng::Camera);
    Scene(Eng::Camera, std::list<Eng::Node>);

    ~Scene();

    void addNode(const std::shared_ptr<Eng::Node>& node, const glm::mat4& finalMatrix);
    void removeFromScene(const std::shared_ptr<Eng::Node>& node);
    void clearScene();
    void render(const glm::mat4& viewMatrix);
    int getSize() const; // Metodo const

private:
    std::vector<std::shared_ptr<Eng::Node>> nodeList; // Nome coerente con il .cpp
    static const int MAX_LIGHTS{ 8 }; // OpenGL limit
    char projectionType{ 'P' }; // Inizializzazione predefinita
    int size{ 0 };
    int current_lights{ 0 };

    Eng::Camera mainCamera;
    glm::mat4 viewMatrix{ 0.0f };
};
