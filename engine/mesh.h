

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
    void rendering(glm::mat4 matrix, void* ptr);
    void renderMesh(glm::mat4 matrix, void* ptr);

    void renderShadowMesh(const glm::mat4& camera);

    static int test();
    ///////////
private: //
    ///////////

    int m_lod;
    Eng::Material m_material;

    std::vector<std::vector<Eng::Vertex*>> m_vertices;
};
