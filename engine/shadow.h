
#pragma once


/////////////
// CLASSES //
/////////////

class ENG_API Shadow : public Eng::Node {
    //////////
public: //

    Shadow(std::shared_ptr<Eng::Mesh> mesh);

    ~Shadow();

public:

    void addVertex(std::shared_ptr<Eng::Vertex> v);


    std::vector<std::shared_ptr<Eng::Vertex>> getVertices();


    virtual bool render(glm::mat4 transform, void* data) override;

private: 


    float getDeepestPoint();

    std::shared_ptr<Eng::Mesh> meshToShadow;

    std::vector<std::shared_ptr<Eng::Vertex>> vertices;
};
