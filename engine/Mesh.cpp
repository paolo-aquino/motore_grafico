#include "Mesh.h"
#include "Node.h"
#include "Material.h"
#include "Texture.h"
#include "Vertex.h"

// FreeGLUT:   
#include <GL/freeglut.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>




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

glm::mat4 render() {
    if (material) {
        // material->bind();
    }
    if (texture) {
        // texture->bind();
    }
    glBegin(GL_TRIANGLES);
    for (GLuint index : cubeIndices) {
        Vertex& v = cubeVertices[index];
        glNormal3f(v.normalVector.x, v.normalVector.y, v.normalVector.nz); // Set normal
        glVertex3f(v.x, v.y, v.z);   // Set vertex
    }
    glEnd();
}

#pragma region  vertex handling

// Add a vertex to the mesh
void Mesh::addVertex(const Vertex& v) {
    vertex.push_back(v);
}

// Get the vertex at a specific index
Vertex Mesh::getVertex(unsigned int index) const {
    if (index < vertex.size()) {
        return vertex[index];
    }
    throw std::out_of_range("Vertex index out of bounds");
}

// Clear all vertices
void Mesh::clearVertices() {
    vertex.clear();
}
#pragma endregion

