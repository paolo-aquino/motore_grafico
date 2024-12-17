#pragma once

#include "Node.h"
#include "Material.h"
#include "Texture.h"
#include"Vertex.h"
class Mesh :
    public Node
{
public:
    Mesh();
    Mesh(Material* material, Texture* texture);
    Material* getMaterial() const;

    void setMaterial(Material* material);
    void renderShadowMesh(glm::mat4 mat);
    glm::mat4 render();
    
    void addVertex(const Vertex& v);
    Vertex getVertex(unsigned int index) const;
    void clearVertices();


private:
    Material *material;
    Texture *texture;
    std::vector<Vertex> vertex;
    
};
