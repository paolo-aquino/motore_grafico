#include "Scene.h" 

//implement add-> it should insert the world matrix in the node, the sort the list
//ligth first

//
Scene::Scene(Eng::Camera camera): mainCamera{ camera }
{
}

Scene::Scene(Eng::Camera camera, std::list<Eng::Node> nodes)
    : mainCamera{camera }, nodeList{ std::array(nodes) }, viewMatrix{ 0.0f }
{
}

Scene::~Scene(void)
{
    // Distruttore
}

void Scene::addNode(const std::shared_ptr<Eng::Node>& node, const glm::mat4& finalMatrix)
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

void Scene::clearScene()
{
    nodeList.clear();
}

void Scene::render()
{   
    //   //glLoadMatrixf(glm::value_ptr(matrix * getFinalMatrix()));
     glm::mat4 viewMatrix = mainCamera->getFinalMatrix();
       for (int i = 0; i < size; ++i) {
           // Generate modelView matrix

           glm::mat4 modelViewMatrix = viewMatrix * nodeList[i]->get(); // * The world coordinates represent the transformation matrix of the node in world space, including any parent transformations.

           glMatrixMode(GL_MODELVIEW);
           glLoadMatrixf(glm::value_ptr(modelViewMatrix));
           nodeList[i]->render(); //glm::mat4 matrix, void* ptr
        }
}



