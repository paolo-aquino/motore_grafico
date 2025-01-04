#pragma once 


class ENG_API Mesh : public Eng::Node
{
public:

    Mesh(std::string, Eng::Material);
    Mesh() {}
    ~Mesh();

    void addVertex(Eng::Vertex*, unsigned int);
    std::vector<Eng::Vertex*> getVertices(unsigned int) const;

    virtual bool render(glm::mat4, void*) override;

    Eng::Material* getMaterial(void);
    
    glm::vec4 getColorBasedOnID(unsigned int);

    static int test(void);

private:

    unsigned int m_lod;
    Eng::Material m_material;
    std::vector<std::vector<Eng::Vertex*>> m_vertices;
};

