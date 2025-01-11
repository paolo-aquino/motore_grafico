/**
 * @file		Mesh.h
 * @brief		Declaration of the Mesh class for managing 3D mesh data, materials, and rendering in the graphics engine.
 *
 * @author		Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author		Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


#pragma once


class ENG_API Mesh : public Eng::Node {
    //////////
public: ///

    Mesh(std::string name, Eng::Material material);
    ~Mesh();

    void addVertex(Eng::Vertex* v, int lod);

    std::vector<Eng::Vertex*> getVertices(int lod);

    virtual bool render(glm::mat4 transform, void* data) override;

    Eng::Material* getMaterial();

    glm::vec4 getColorBasedOnId(int id);

    static int test();
    ///////////
private: //
    ///////////

    int m_lod;
    Eng::Material m_material;

    std::vector<std::vector<Eng::Vertex*>> m_vertices;
};
