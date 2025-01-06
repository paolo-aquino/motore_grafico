#pragma once 


class ENG_API Mesh : public Eng::Node
{
public:

    Mesh(std::string, Eng::Material);
    Mesh() {}
    ~Mesh();

    void addVertex(std::shared_ptr<Eng::Vertex>, unsigned int);
    std::vector<std::shared_ptr<Eng::Vertex>> getVertices(unsigned int) const;

    virtual bool render(glm::mat4, void*) override;

    std::shared_ptr<Eng::Material> getMaterial(void);
    
    glm::vec4 getColorBasedOnID(unsigned int);

    static int test(void);

private:

    unsigned int m_lod;
    std::shared_ptr<Eng::Material> m_material;
    std::vector<std::vector<std::shared_ptr<Eng::Vertex>>> m_vertices;
};

