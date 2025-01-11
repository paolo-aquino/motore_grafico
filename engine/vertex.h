/**
 * @file		Vertex.h
 * @brief		Declaration of the Vertex class for representing 3D vertex data, including position, normal, and texture coordinates.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once


class ENG_API Vertex {

public://

    Vertex(const glm::vec3 position = glm::vec3{ 0.0f }, const glm::vec3 normal = glm::vec3{ 0.0f },
        const glm::vec2 textureCoordinates = glm::vec2{ 0.0f });

    ~Vertex();

    glm::vec3 getPosition();


    glm::vec3 getNormal();


    glm::vec2 getTextureCoordinates();

    void setTextureCoordinates(glm::vec2 textCoord);

private:

    glm::vec3 m_position;

    glm::vec3 m_normal;

    glm::vec2 m_textureCoordinates;
};
