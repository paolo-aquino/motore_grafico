#include "engine.h"
//

ENG_API Eng::Mesh::Mesh(std::string name, Eng::Material material) : Eng::Node::Node{ name },
m_material{ material }, m_lod{ 0 } {}
ENG_API Eng::Mesh::~Mesh() {}

void ENG_API Eng::Mesh::addVertex(Eng::Vertex* v, int lod) {
    if (m_vertices.size() <= lod) {
        std::vector<Eng::Vertex*> tempVec;
        tempVec.push_back(v);
        m_vertices.push_back(tempVec);
    }
    else
        m_vertices.at(lod).push_back(v);
}

std::vector<Eng::Vertex*> ENG_API Eng::Mesh::getVertices(int lod) {
    return m_vertices.at(lod);
}


bool ENG_API Eng::Mesh::render(glm::mat4 matrix,void* ptr) {
    rendering(matrix, ptr);
    /*
    m_material.render(matrix, ptr);
    glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));
    glFrontFace(GL_CCW);
    glBegin(GL_TRIANGLES);
    //render with the scale
    for (Vertex* v : m_vertices.at(m_lod)) {
        glColor4fv(glm::value_ptr(getColorBasedOnId(getId())));
        glNormal3fv(glm::value_ptr(v->getNormal()*getScale()));
        glTexCoord2fv(glm::value_ptr(v->getTextureCoordinates()*getScale()));
        glVertex3fv(glm::value_ptr(v->getPosition()*getScale()));
    }
    glEnd();
    return true;
    */
    return true;
}


Eng::Material ENG_API* Eng::Mesh::getMaterial() {
	return &m_material;
}

glm::vec4 ENG_API Eng::Mesh::getColorBasedOnId(int id)
{
    float r = (float)((id >> 16) & 0xFF) / 255.0f;
    float g = (float)((id >> 8) & 0xFF) / 255.0f;
    float b = (float)((id >> 0) & 0xFF) / 255.0f;
    glm::vec4 color = glm::vec4(r, g, b, 1.0f);
    return color;
}


void ENG_API Eng::Mesh::rendering(glm::mat4 matrix, void* ptr){
    renderMesh(matrix, ptr);
    renderShadowMesh(matrix);
}


void ENG_API Eng::Mesh::renderMesh(glm::mat4 matrix, void* ptr){
    m_material.render(matrix, ptr);
    glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));
    glFrontFace(GL_CCW);
    glBegin(GL_TRIANGLES);
    //render with the scale
    for (Vertex* v : m_vertices.at(m_lod)) {
        glColor4fv(glm::value_ptr(getColorBasedOnId(getId())));
        glNormal3fv(glm::value_ptr(v->getNormal() * getScale()));
        glTexCoord2fv(glm::value_ptr(v->getTextureCoordinates() * getScale()));
        glVertex3fv(glm::value_ptr(v->getPosition() * getScale()));
    }
    glEnd();
}

void ENG_API Eng::Mesh::renderShadowMesh(const glm::mat4& matrix) {
    glm::mat4 shadowMatrix = glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, 0.0f, 1.0f));
    glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix() * shadowMatrix));


    glDisable(GL_LIGHTING);
    glBegin(GL_TRIANGLES);
    //render with the scale
    for (Vertex* v : m_vertices.at(m_lod)) {
        glNormal3fv(glm::value_ptr(v->getNormal() * getScale()));
        glColor3f(0.0f, 0.0f, 0.0f);
        glVertex3fv(glm::value_ptr(v->getPosition() * getScale()));
    }
    glEnd();
    glEnable(GL_LIGHTING);
}








int ENG_API Eng::Mesh::test() {
    // Create a mock material
    Eng::Material mockMaterial;

    // Create a Mesh instance
    Eng::Mesh mesh("TestMesh", mockMaterial);

    // Verify the name and material
    assert(mesh.getName() == "TestMesh");
    std::cout<< mesh.getMaterial() <<std::endl;
    std::cout<< &mockMaterial <<std::endl;
    assert(mesh.getMaterial()->getId() == mockMaterial.getId());

    // Mock vertices
    Eng::Vertex v1(glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(0.5f, 0.5f));
    Eng::Vertex v2(glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(1.0f, 0.0f));
    Eng::Vertex v3(glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec2(0.0f, 1.0f));

    // Add vertices to the mesh
    mesh.addVertex(&v1, 0);
    mesh.addVertex(&v2, 0);
    mesh.addVertex(&v3, 0);

    // Verify vertices
    std::vector<Eng::Vertex*> vertices = mesh.getVertices(0);
    assert(vertices.size() == 3);
    assert(vertices[0] == &v1);
    assert(vertices[1] == &v2);
    assert(vertices[2] == &v3);

    // Test color based on ID
    int testId = 0x123456;
    glm::vec4 expectedColor = glm::vec4(0x12 / 255.0f, 0x34 / 255.0f, 0x56 / 255.0f, 1.0f);
    assert(mesh.getColorBasedOnId(testId) == expectedColor);

    // Mock transformation matrix and data pointer for rendering
    glm::mat4 mockMatrix = glm::mat4(1.0f);
    void* mockData = nullptr;

    // Call render (assumes OpenGL context is set up)
    bool renderSuccess = mesh.render(mockMatrix, mockData);
    assert(renderSuccess);

    std::cout << "Mesh class tests passed!" << std::endl;
    return 0;
}