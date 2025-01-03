#include "Scene.h" 


//
ENG_API Eng::Scene::Scene(Eng::Camera camera) : mainCamera{ camera }, size{ 0 }, current_lights{0}
{
}

//
ENG_API Eng::Scene::Scene(Eng::Camera camera, Eng::Node root) : mainCamera{ camera }, root{root}, size{0}, current_lights{0}
{
}

ENG_API Eng::Scene::Scene(Eng::Camera camera, std::list<Eng::Node> nodes)
    : mainCamera{camera }, nodeList{ std::array(nodes) }, viewMatrix{ 0.0f }, size{ 0 }, current_lights{ 0 }
{
}

ENG_API Eng::Scene::~Scene(void)
{
    // Distruttore
}

ENG_API void Eng::Scene::addNode(const std::shared_ptr<Eng::Node>& node, const glm::mat4& finalMatrix)
{   
    // Use dynamic_pointer_cast to verify if type light, if it is it need to be at the fron of the list
    auto lightNode = std::dynamic_pointer_cast<Eng::Light>(node);
    if (lightNode) {
        if (current_lights == MAX_LIGHTS) {
            throw std::logic_error("To many lights, max supported " + std::to_string(MAX_LIGHTS));
        }
        nodeList.insert(nodeList.begin(), node);
        current_lights++;
    }
    else {
        nodeList.push_back(node);
    }
    size++;
}

ENG_API void Eng::Scene::clearScene()
{
    nodeList.clear();
}

ENG_API void Eng::Scene::render()
{   
    // Clear Buffers
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //   //glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));
    glm::mat4 viewMatrix = mainCamera->getFinalMatrix();
    // Get Projection matrix
    glm::mat4 projectionMatrix = mainCamera->getProjectionMatrix();

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projectionMatrix));
    glMatrixMode(GL_MODELVIEW);

    for (int i = 0; i < size; ++i) {
        // Generate modelView matrix
        auto rendering_node = nodeList[i]->get()
        glm::mat4 modelViewMatrix = viewMatrix * rendering_node; // * The world coordinates represent the transformation matrix of the node in world space, including any parent transformations.

        addRootChildToRenderList(root);

        glMatrixMode(GL_MODELVIEW);
        glLoadMatrixf(glm::value_ptr(modelViewMatrix));
        rendering_node->render(); //glm::mat4 matrix, void* ptr
    }
    glutSwapBuffers();
}

void ENG_API Eng::addRootChildToRenderList(const std::shared_ptr<Eng::Node>& node) {
    renderList.addNode(node);
    for (const auto& child : node->getChildren()) {
        traverseAndAddToRenderList(child);
    }
    
}



