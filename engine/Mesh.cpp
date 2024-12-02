#include "Mesh.h"



// Constructor
Mesh::Mesh() : material(nullptr), texture(nullptr) {}

Mesh::Mesh(Material *material, Texture *texture) : material(material), texture(texture) {}

//Getter and Setter

Material* Mesh::getMaterial() const {
    return material;
}
void Mesh::setMaterial(Material* newMaterial) {//TODO: check if we need to destroi material, or if its shared
    material = newMaterial; 
}

void Mesh::renderShadowMesh(glm::mat4 mat) {
    }