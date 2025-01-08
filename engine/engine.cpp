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

// C/C++:
#include <algorithm>
#include <source_location>
#include <functional>
#include <stdio.h>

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
    bool zBufferFlag;
    bool isMainLoopRunning;

    // Window:
    int windowID;
    glm::mat4 perspective;
    glm::mat4 ortho;

    // OvoReader:
    OvoReader reader;

    // List:
    List list;

    // Camera:
    std::shared_ptr<Camera> activeCamera;
    std::vector<std::shared_ptr<Camera>> cameras;
    
    // Colors-alpha:
    float red;
    float green;
    float blue;
    float alpha;

    /**
     * Constructor.
     */
    Reserved() : initFlag{ false }, zBufferFlag{ false }, isMainLoopRunning{ false },
        windowID{ 0 }, reader{ Eng::OvoReader::OvoReader() }, activeCamera{ std::make_shared<Camera>() },
        red{ 0.0f }, green{ 0.0f }, blue{ 0.0f }, alpha{ 1.0f }
    {
    }
};


////////////////////////
// BODY OF CLASS Base //
////////////////////////


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Constructor.
 */
ENG_API Eng::Base::Base() : reserved(std::make_unique<Eng::Base::Reserved>())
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
Eng::Base ENG_API& Eng::Base::getInstance()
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
    int argc = 1;
    char* argv[] = { (char*)"engine" };

    //Glut init
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    reserved->windowID = glutCreateWindow("Graphics Engine");

    if (!glutGetWindow()) {
        std::cerr << "ERROR: Failed to create OpenGL context" << std::endl;
        return false;
    }

    glLightModelf(GL_LIGHT_MODEL_LOCAL_VIEWER, 1.0f);
    glEnable(GL_DEPTH_TEST); // Enable depth testing
    glEnable(GL_LIGHTING); // Enable lighting
    // Enable normal normalization
    glEnable(GL_NORMALIZE);

    // Set the background color for the rendering context
    glClearColor(.0f, .0f, 0.f, 1.0f); // Dark background
glutDisplayFunc(Eng::Base::displayCallback);
    std::cout << "OpenGL context initialized successfully" << std::endl;

    // Check OpenGL version:
    std::cout << "OpenGL context" << std::endl;
    std::cout << "   version  . . : " << glGetString(GL_VERSION) << std::endl;
    std::cout << "   vendor . . . : " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "   renderer . . : " << glGetString(GL_RENDERER) << std::endl;
    return true;
}
    // Set callback functions
    

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Free internal components.
 * @return TF
 */
bool ENG_API Eng::Base::free()
{
    // Not initialized?
    if (!reserved->initFlag)
    {
        std::cout << "ERROR: engine not initialized" << std::endl;
        return false;
    }

    reserved->isMainLoopRunning = false;
    FreeImage_DeInitialise();
    glutDestroyWindow(glutGetWindow());

    std::cout << "OpenGL context destroyed" << std::endl;

    // Done:
    std::cout << "[<] " << LIB_NAME << " deinitialized" << std::endl;
    reserved->initFlag = false;
    return true;
}

void ENG_API Eng::Base::reshapeCallback(int width, int height)
{
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    //create a perspective matrix with a 45 degree field of view and a near and far plane
    reserved->perspective = glm::perspective(glm::radians(80.0f), (float)width / (float)height, 1.0f, 1000.0f);
    reserved->ortho = glm::ortho(0.0f, (float)width, 0.0f, (float)height, 1.0f, -1.0f);
    glLoadMatrixf(glm::value_ptr(reserved->perspective));
    glMatrixMode(GL_MODELVIEW);
}

void ENG_API Eng::Base::displayCallback()
{
    Eng::Base& instance = Eng::Base::getInstance();

    instance.clearWindow();

    glm::mat4x4 customMatrix = glm::mat4x4(
        glm::vec4(1.589005f, 0.0f, 0.0f, 0.0f),  // First column
        glm::vec4(0.0f, 1.191754f, 0.0f, 0.0f),  // Second column
        glm::vec4(0.0f, 0.0f, -1.020202f, -1.0f), // Third column
        glm::vec4(0.0f, 0.0f, -2.020202f, 0.0f)   // Fourth column
    );

    // Continue with normal rendering
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(customMatrix));
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    // Clear the screen:         
    glClearColor(instance.reserved->red, instance.reserved->green, instance.reserved->blue, 1.0f); // RGBA components
    glClear(GL_COLOR_BUFFER_BIT);

    // Set a matrix to move our triangle: 
    glm::mat4 translation = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -40.0f));
    glm::mat4 rotationZ = glm::rotate(glm::mat4(1.0f), glm::radians(20.0f), glm::vec3(0.0f, 0.0f, 1.0f));


    // Compute model matrix:
    glm::mat4 f = translation * rotationZ;
    // Set model matrix as current OpenGL matrix:
    glLoadMatrixf(glm::value_ptr(f));


}

void ENG_API Eng::Base::addCamera(std::shared_ptr<Camera> camera) {
    reserved->cameras.push_back(camera);
}

std::shared_ptr<Eng::Node> ENG_API Eng::Base::loadScene(std::string pathName)
{
    std::shared_ptr<Eng::Node> root = reserved->reader.readFile(pathName.c_str());
    reserved->list.addEntry(root);
    return root;
}

void ENG_API Eng::Base::setActiveCamera(Camera camera)
{
    reserved->activeCamera = std::make_shared<Camera>(camera);
}

Eng::Node ENG_API Eng::Base::loadNode(std::string pathName)
{
    std::shared_ptr<Eng::Node> object = reserved->reader.readFile(pathName.c_str());
    return std::move(*object);
}

void ENG_API Eng::Base::addNode(std::shared_ptr<Node> node) {
    reserved->list.addEntry(node);
}


void ENG_API Eng::Base::writeOnScreen(std::string text, glm::vec3 color, glm::vec2 coord, int textType)
{
    // 2D
// Set orthographic projection:
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(reserved->ortho));
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(glm::value_ptr(glm::mat4(1.0f)));

    // Write 2D text
    glDisable(GL_LIGHTING);
    glColor3f(color.x, color.y, color.z);
    glRasterPos2f(coord.x, coord.y);

    switch (textType) {
    case 1:
        glutBitmapString(GLUT_BITMAP_8_BY_13, (unsigned char*)text.c_str());
        break;
    case 2:
        glutBitmapString(GLUT_BITMAP_9_BY_15, (unsigned char*)text.c_str());
        break;
    case 3:
        glutBitmapString(GLUT_BITMAP_TIMES_ROMAN_10, (unsigned char*)text.c_str());
        break;
    case 4:
        glutBitmapString(GLUT_BITMAP_TIMES_ROMAN_24, (unsigned char*)text.c_str());
        break;
    case 5:
        glutBitmapString(GLUT_BITMAP_HELVETICA_10, (unsigned char*)text.c_str());
        break;
    case 6:
        glutBitmapString(GLUT_BITMAP_HELVETICA_12, (unsigned char*)text.c_str());
        break;
    case 7:
        glutBitmapString(GLUT_BITMAP_HELVETICA_18, (unsigned char*)text.c_str());
        break;
    }

    // Re-enable lighting
    glEnable(GL_LIGHTING);
}

void ENG_API Eng::Base::startTimer(void(*func)(int), int time)
{
    glutTimerFunc(time, func, 0);
}

Eng::List ENG_API* Eng::Base::getList()
{
    return &reserved->list;
}

bool ENG_API Eng::Base::clearList() {
    reserved->list.clear();
    return true;
}

void ENG_API Eng::Base::setKeyboardCallback(void (*func)(unsigned char key, int x, int y)) {
    glutKeyboardFunc(func);
}

void ENG_API Eng::Base::removeObjectPickedCallback() {
    glutMouseFunc(NULL);
}

void ENG_API Eng::Base::setClickedObjectCallback(void (*func)(std::shared_ptr<Node> n, bool mousePressed)) {
    static std::function<void(int, int)> lambdaWrapper = [this, func](int x, int y) {
        if (x == -1 && y == -1)
            return func(nullptr, false);

        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glViewport(0, 0, glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));

        glMatrixMode(GL_PROJECTION);
        glLoadMatrixf(glm::value_ptr(reserved->perspective));
        glMatrixMode(GL_MODELVIEW);
        glLoadMatrixf(glm::value_ptr(reserved->activeCamera->getInverseMatrix()));

        reserved->list.render(reserved->activeCamera->getInverseMatrix(), (void*)true);


        unsigned char pixel[4];
        glReadPixels(x, glutGet(GLUT_WINDOW_HEIGHT) - y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);

        glEnable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);

        int id = (pixel[0] << 16) | (pixel[1] << 8) | (pixel[2] << 0);
        std::shared_ptr<Node> n = std::shared_ptr<Eng::Node>(reserved->list.getObjectById(id));
        if (n != nullptr) {
            return func(n, true);
        }
        return func(nullptr, false);
        };

    //call lambdaWrapper when mouse left button is pressed
    glutMouseFunc([](int button, int state, int x, int y) {
        if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
            Base::getInstance().clearWindow();
            lambdaWrapper(x, y);
        }
        if (button == GLUT_LEFT_BUTTON && state == GLUT_UP) {
            lambdaWrapper(-1, -1);
        }
        });
}

void ENG_API Eng::Base::setSpecialCallback(void (*func)(int key, int x, int y)) {
    glutSpecialFunc(func);
}

void ENG_API Eng::Base::setWindowResizeHandler(void(*func)(int, int))
{
    glutReshapeFunc(func);
}

bool ENG_API Eng::Base::isRunning() {
    return reserved->isMainLoopRunning;
}

void ENG_API Eng::Base::clearWindow() {
    glClearColor(reserved->red, reserved->green, reserved->blue, reserved->alpha);

    if (reserved->zBufferFlag) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
    else {
        glClear(GL_COLOR_BUFFER_BIT);
    }
}

void ENG_API Eng::Base::swapBuffers() {
    glutSwapBuffers();
}

void ENG_API Eng::Base::setZBufferUsage(bool status) {
    reserved->zBufferFlag = status;
}

void ENG_API Eng::Base::start() {
    reserved->isMainLoopRunning = true;
}

void ENG_API Eng::Base::postWindowRedisplay() {
    glutPostWindowRedisplay(reserved->windowID);
}

void ENG_API Eng::Base::execZBufferSetup() {
    glEnable(GL_DEPTH_TEST);
    glClearDepth(1.0f);
    glDepthFunc(GL_LESS);
}

void ENG_API Eng::Base::update() {
    glutMainLoopEvent();
}

void ENG_API Eng::Base::refreshAndSwapBuffers()
{
    glutPostWindowRedisplay(reserved->windowID);
    glutSwapBuffers();
}

void ENG_API Eng::Base::setBackgroundColor(float r, float g, float b, float a)
{
    reserved->red = r;
    reserved->green = g;
    reserved->blue = b;
    reserved->alpha = a;
}