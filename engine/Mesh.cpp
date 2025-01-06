#include "engine.h" 

ENG_API Eng::Mesh::Mesh(std::string name, Eng::Material material) : Eng::Node::Node{name},
m_material{ std::make_shared<Eng::Material>(material) }, m_lod{ 0 } {}
ENG_API Eng::Mesh::~Mesh() {}

void ENG_API Eng::Mesh::addVertex(std::shared_ptr<Eng::Vertex> v, unsigned int lod) {
    if (m_vertices.size() <= lod) {
        std::vector<std::shared_ptr<Eng::Vertex>> tempVec;
        tempVec.push_back(v);
        m_vertices.push_back(tempVec);
    }
    else
        m_vertices.at(lod).push_back(v);
}

std::vector<std::shared_ptr<Eng::Vertex>> ENG_API Eng::Mesh::getVertices(unsigned int lod) const {
    return m_vertices.at(lod);
}

bool ENG_API Eng::Mesh::render(glm::mat4 matrix, void* data) {

    m_material->render(matrix, data); //render material, that render texture
    glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));
    glFrontFace(GL_CCW);
    glBegin(GL_TRIANGLES);

    for (std::shared_ptr<Eng::Vertex> v : m_vertices.at(m_lod)) {
        glColor4fv(glm::value_ptr(getColorBasedOnID(getID())));
        glNormal3fv(glm::value_ptr(v->getNormal() * getScale()));
        glTexCoord2fv(glm::value_ptr(v->getTextureCoordinates() * getScale()));
        glVertex3fv(glm::value_ptr(v->getPosition() * getScale()));
    }
    glEnd();
    return true;
}

std::shared_ptr<Eng::Material> ENG_API Eng::Mesh::getMaterial(void) {
    return m_material;
}

glm::vec4 ENG_API Eng::Mesh::getColorBasedOnID(unsigned int id)
{
    float r = (float)((id >> 16) & 0xFF) / 255.0f;
    float g = (float)((id >> 8) & 0xFF) / 255.0f;
    float b = (float)((id >> 0) & 0xFF) / 255.0f;
    glm::vec4 color = glm::vec4(r, g, b, 1.0f);
    return color;
}