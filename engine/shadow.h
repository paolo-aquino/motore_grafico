
#pragma once


/////////////
// CLASSES //
/////////////

class ENG_API Shadow : public Eng::Node {
    //////////
public: //

    Shadow(Eng::Mesh* mesh);

    ~Shadow();

public:

    void addVertex(Eng::Vertex* v);


    std::vector<Eng::Vertex*> getVertices();


    virtual bool render(glm::mat4 transform, void* data) override;

private: 


    float getDeepestPoint();

    Eng::Mesh* meshToShadow;

    std::vector<Eng::Vertex*> vertices;
};
