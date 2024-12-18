#include "engine.h"


ENG_API int Eng::Node::test(void) {
    Eng::Node rootNode{ "RootNode" };
    assert(rootNode.getParent() == nullptr);
    assert(rootNode.getLocalMatrix() == glm::mat4(1.0f));
    assert(rootNode.getScale() == 1.0f);

    // Test setParent
    Eng::Node childNode{ "ChildNode" };
    rootNode.addChild(&childNode);
    assert(childNode.getParent() == &rootNode);
    assert(rootNode.getNumberOfChildren() == 1);

    // Test removeChild
    rootNode.removeChild(&childNode);
    assert(childNode.getParent() == nullptr);
    assert(rootNode.getNumberOfChildren() == 0);

    // Test setLocalMatrix
    glm::mat4 newLocalMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(1.0f, 2.0f, 3.0f));
    rootNode.setLocalMatrix(newLocalMatrix);
    assert(rootNode.getLocalMatrix() == newLocalMatrix);

    // Test world position
    glm::vec3 newPosition{ 5.0f, 6.0f, 7.0f };
    rootNode.setWorldPosition(newPosition);
    assert(rootNode.getWorldPosition() == newPosition);

    // Test scale
    rootNode.setScale(2.0f);
    assert(rootNode.getScale() == 2.0f);

    // Test getFinalMatrix
    Eng::Node parentNode{ "ParentNode" };
    parentNode.setLocalMatrix(glm::scale(glm::mat4(1.0f), glm::vec3(2.0f)));
    parentNode.addChild(&rootNode);
    glm::mat4 expectedFinalMatrix = parentNode.getLocalMatrix() * rootNode.getLocalMatrix();
    assert(rootNode.getFinalMatrix() == expectedFinalMatrix);
}