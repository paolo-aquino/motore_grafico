#include "engine.h"


ENG_API int Eng::Mesh::test(void) {

    Eng::Material material{ "TestMaterial", glm::vec4{0.1f}, glm::vec4{0.2f}, glm::vec4{0.3f}, glm::vec4{0.4f}, 32.0f };
    Eng::Mesh mesh{ "TestMesh", material };

    assert(mesh.getMaterial()->getShininess() == 32.0f);

    // Add vertex
    Eng::Vertex vertex1{ glm::vec3{0.0f, 0.0f, 0.0f}, glm::vec3{1.0f, 0.0f, 0.0f}, glm::vec2{0.0f, 0.0f} };
    Eng::Vertex vertex2{ glm::vec3{1.0f, 0.0f, 0.0f}, glm::vec3{0.0f, 1.0f, 0.0f}, glm::vec2{1.0f, 0.0f} };
    mesh.addVertex(&vertex1, 0);
    mesh.addVertex(&vertex2, 0);

    // Test Vertex
    auto vertices = mesh.getVertices(0);
    assert(vertices.size() == 2);
    assert(vertices[0] == &vertex1);
    assert(vertices[1] == &vertex2);
}