#include "engine.h"
//

ENG_API Eng::Shadow::Shadow(Mesh* mesh) : Node("ShadowOf" + mesh->getName()), m_meshToShadow{ mesh }
{
	for (Eng::Vertex* v : mesh->getVertices(0)) {
		addVertex(v);
	}
}


ENG_API Eng::Shadow::~Shadow() {}

void ENG_API Eng::Shadow::addVertex(Eng::Vertex* v)
{
	float deepestPoint = getDeepestPoint();
	glm::vec3 position = v->getPosition();
	position.y = deepestPoint+0.0f;
	Eng::Vertex* projectedVertex = new Vertex(position, v->getNormal());
	m_vertices.push_back(projectedVertex);
}

std::vector<Eng::Vertex*> ENG_API Eng::Shadow::getVertices()
{
	return m_vertices;
}

bool ENG_API Eng::Shadow::render(glm::mat4, void*)
{
    // Enable blending for semi-transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Enable depth testing to respect scene depth
    glEnable(GL_DEPTH_TEST);

    // Define a very dark shadow material
    glm::vec4 darkShadowColor(0.0f, 0.0f, 0.0f, 0.8f); // 80% opacity

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(darkShadowColor));
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(darkShadowColor));
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f); // No shininess

    // Render shadow geometry
    glBegin(GL_TRIANGLES);
    for (Eng::Vertex* v : m_vertices) {
        glNormal3fv(glm::value_ptr(v->getNormal()));
        glVertex3fv(glm::value_ptr(v->getPosition()));
    }
    glEnd();

    // Cleanup: Disable blending
    glDisable(GL_BLEND);

    return true;
}

float ENG_API Eng::Shadow::getDeepestPoint()
{
	std::vector<Eng::Vertex*> vertices = m_meshToShadow->getVertices(0);
	float deepestPoint = vertices.at(0)->getPosition().y;
	for (Eng::Vertex* v : vertices) {
		if (v->getPosition().y < deepestPoint)
			deepestPoint = v->getPosition().y;
	}
	return deepestPoint;
}
