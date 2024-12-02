#pragma once

#include "Node.h"
#include "Material.h"
#include "Texture.h"

class Mesh :
    public Node
{
public:
    Mesh();
    Mesh(Material* material, Texture* texture);
    Material* getMaterial() const;

    void setMaterial(Material* material);
    void renderShadowMesh(glm::mat4 mat);

private:
    Material *material;
    Texture *texture;
    
};
