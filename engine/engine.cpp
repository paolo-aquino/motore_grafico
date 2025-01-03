/**
 * @file		engine.cpp
 * @brief	Graphics engine main file
 * 
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */



//////////////
// #INCLUDE //
//////////////

   // Main include:
   #include "engine.h"
   #include <algorithm>
   
   // C/C++:
   #include <iostream>   
   #include <source_location>



/////////////////////////
// RESERVED STRUCTURES //
/////////////////////////

/**
 * @brief Base class reserved structure (using PIMPL/Bridge design pattern https://en.wikipedia.org/wiki/Opaque_pointer).
 */
struct Eng::Base::Reserved
{
   // Flags:
   bool initFlag;
   

   /**
    * Constructor.
    */
   Reserved() : initFlag{ false } 
   {}
};



////////////////////////
// BODY OF CLASS Base //
////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Constructor.
 */
ENG_API Eng::Base::Base() : m_reserved(std::make_unique<Eng::Base::Reserved>())
{  
#ifdef _DEBUG   
   std::cout << "[+] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Destructor.
 */
ENG_API Eng::Base::~Base()
{
#ifdef _DEBUG
   std::cout << "[-] " << std::source_location::current().function_name() << " invoked" << std::endl;
#endif
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Gets a reference to the (unique) singleton instance.
 * @return reference to singleton instance
 */
Eng::Base ENG_API &Eng::Base::getInstance()
{
   static Base instance;
   return instance;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Init internal components. 
 * @return TF
 */
bool ENG_API Eng::Base::init()
{
   // Already initialized?
   if (m_reserved->initFlag)
   {
      std::cout << "ERROR: engine already initialized" << std::endl;
      return false;
   }

   if (!initOpenGL()) {
       std::cout << "ERROR: failed to initialize OpenGL" << std::endl;
       return false;
   }

   registerCallBacks();
   
   // Done:
   std::cout << "[>] " << LIB_NAME << " initialized" << std::endl;
   m_reserved->initFlag = true;
   return true;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Free internal components.
 * @return TF
 */
bool ENG_API Eng::Base::free()
{
   // Not initialized?
   if (!m_reserved->initFlag)
   {
      std::cout << "ERROR: engine not initialized" << std::endl;
      return false;
   }

   freeOpenGL();

   // Done:
   std::cout << "[<] " << LIB_NAME << " deinitialized" << std::endl;
   m_reserved->initFlag = false;
   return true;
}

                                
ENG_API bool Eng::Base::initOpenGL() {

    int argc = 1;
    char* argv[] = { (char*)"engine" };

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    m_windowID = glutCreateWindow("Graphics Engine");

    if (!glutGetWindow()) {
        std::cout << "ERROR: Failed to create OpenGL context" << std::endl;
        return false;
    }

    glLightModelf(GL_LIGHT_MODEL_LOCAL_VIEWER, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    std::cout << "OpenGL context initialized successfully" << std::endl;

    std::cout << "OpenGL context" << std::endl;
    std::cout << "  version   . . . : " << glGetString(GL_VERSION) << std::endl;
    std::cout << "  vendor    . . . : " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "  renderer  . . . : " << glGetString(GL_RENDERER) << std::endl;

    return true;
}

ENG_API void Eng::Base::freeOpenGL() {
    glutDestroyWindow(glutGetWindow());
    std::cout << "OpenGL context destroyed" << std::endl;
}

ENG_API void Eng::Base::setActiveCamera(Eng::Camera* camera) {
    m_activeCamera = camera;
}

ENG_API Eng::Camera* Eng::Base::getActiveCamera() const {
    return m_activeCamera;
}

ENG_API void Eng::Base::renderScene() {
    if (!m_activeCamera) {
        std::cerr << "ERROR: No active camera set for rendering" << std::endl;
        return;
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 viewMatrix = m_activeCamera->getFinalMatrix();

    glm::mat4 projectionMatrix = m_activeCamera->getProjectionMatrix();

    calculateFPS();

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projectionMatrix));
    glMatrixMode(GL_MODELVIEW);

    //TODO CLEAR LIST

    traverseAndAddToRenderList(m_rootNode);

    //TODO RENDER ALL NODES

    glutSwapBuffers();
}

ENG_API void Eng::Base::calculateFPS() {
    m_frameCount++;
    float currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    float elapsed = currentTime - m_lastFpsUpdateTime;

    if (elapsed >= 1.0f) {
        m_fps = m_frameCount / elapsed;
        m_frameCount = 0;
        m_lastFpsUpdateTime = currentTime;
    }

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT), -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2i(10, glutGet(GLUT_WINDOW_HEIGHT) - 20);
    std::string fpsText = "FPS: " + std::to_string(static_cast<int>(m_fps));
    for (char c : fpsText) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }

    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

ENG_API void Eng::Base::traverseAndAddToRenderList(const Node* node) {
    glm::mat4 worldCoordinates = node->getFinalMatrix();

    //TODO add node to render list

    for (const auto& child : node->getChildren()) {
        traverseAndAddToRenderList(child);
    }
}

ENG_API void Eng::Base::requestExit() {
    m_exitFlag = true;
}

ENG_API void Eng::Base::run() {
    glutMainLoop();
}

ENG_API void Eng::Base::loadScene(const std::string& fileName) {
    //TODO ovoreader

    std::cout << "Printing scene " << fileName << std::endl;

    //TODO render graph
}

ENG_API void Eng::Base::registerCallBacks() const {
    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutKeyboardFunc(keyboardCallback);
    glutSpecialFunc(specialCallback);
    glutCloseFunc(closeCallback);

    glutIdleFunc([]() {
        glutPostRedisplay();
        });
}

void Eng::displayCallback() {
    auto& engine = Eng::Base::getInstance();

    engine.renderScene();
}

void Eng::reshapeCallback(int width, int height) {
    std::cout << "[reshape func invoked]" << std::endl;

    if (height == 0)
        height = 1;

    float aspectRatio = static_cast<float>(width) / height;

    glViewport(0, 0, width, height);

    auto& engine = Eng::Base::getInstance();
    auto activeCamera = engine.getActiveCamera();

    if (activeCamera) {
        //TODO DA COMPLETARE
        glm::mat4 projection = activeCamera->getProjectionMatrix();
        glMatrixMode(GL_PROJECTION);
        glLoadMatrixf(glm::value_ptr(projection));
        glMatrixMode(GL_MODELVIEW);
    }
    else {
        std::cout << "ERROR: No active camera available" << std::endl;
    }
}

void Eng::keyboardCallback(unsigned char key, int x, int y) {
    auto& engine = Eng::Base::getInstance();
    static bool wireframe = false;

    switch (key) {
    case 27:
        engine.requestExit();
        glutLeaveMainLoop();
        break;

    case 'w':
        wireframe = !wireframe;
        glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
        break;

    default:
        std::cout << "Unhandled key: " << key << std::endl;
    }

    glutPostRedisplay();
}

void Eng::specialCallback(int key, int x, int y) {
    const float rotationSpeed = 1.0f;
    auto& engine = Eng::Base::getInstance();

    switch (key) {
    case GLUT_KEY_UP:
        std::cout << "Up key pressed" << std::endl;
        break;

    case GLUT_KEY_DOWN:
        std::cout << "Down key pressed" << std::endl;
        break;

    case GLUT_KEY_LEFT:
        std::cout << "Left key pressed" << std::endl;
        break;

    case GLUT_KEY_RIGHT:
        std::cout << "Right key pressed" << std::endl;
        break;

    default:
        std::cout << "Unhandled special key: " << key << std::endl;
    }

    glutPostRedisplay();
}

void Eng::closeCallback() {
    std::cout << "[close func invoked]" << std::endl;
}

