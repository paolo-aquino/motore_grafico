/**
 * @file		engine.cpp
 * @brief	Graphics engine main file
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */


 //////////////
 // #INCLUDE ////
 //////////////

// Main include:
#include "engine.h"

// C/C++:
#include <algorithm>
#include <source_location>
#include <functional>
#include <stdio.h>
#include <cassert>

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
    bool isPerspective;

    // Window:
    int windowID;

    float zNear;
    float zFar;

    glm::mat4 perspective;
    float fovy;

    glm::mat4 ortho;
    

    // OvoReader:
    OvoReader reader;

    // List:
    List list;

    // Camera:
    Camera* activeCamera;
    
    // Colors-alpha:
    float red;
    float green;
    float blue;
    float alpha;

    /**
     * Constructor.
     */
    Reserved() : initFlag{ false }, zBufferFlag{ false }, isMainLoopRunning{ false }, isPerspective{true},
        windowID{ 0 }, zNear{ 0.001f }, zFar{ 100.0f }, fovy{80.0f}, reader {
        Eng::OvoReader::OvoReader()
    }, activeCamera{ nullptr },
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
bool ENG_API Eng::Base::init(const char* title, int width, int height, int argc, char** argv)
{
    if (!reserved->initFlag) {
        FreeImage_Initialise();

        // Init context:
        if (reserved->zBufferFlag) {
            glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
        }
        else {
            glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE);
        }

        if (argv == nullptr) {
            static char* defaultArg[] = { (char*)"engine" };
            argv = defaultArg;
        }

        //char* argv[] = { (char*)"engine" };
       

        glutInitWindowPosition(100, 100);
        glutInitWindowSize(width, height);

        // FreeGLUT can parse command-line params, in case:
        glutInit(&argc, argv);

        // Set some optional flags:
        glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

        // Enable Z buffer if it's required
        if (reserved->zBufferFlag) execZBufferSetup();

        // Create window
        reserved->windowID = glutCreateWindow(title);

        // Set callback functions
        glutDisplayFunc(displayCallback);
        //Enable Z-Buffer
        glEnable(GL_DEPTH_TEST);
        //Enable face culling
        glEnable(GL_CULL_FACE);
        //Enable smooth shading
        glShadeModel(GL_SMOOTH);
        //enable texture
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_NORMALIZE);
    }

    std::cout << "OpenGL context" << std::endl;
    std::cout << "   version  . . : " << glGetString(GL_VERSION) << std::endl;
    std::cout << "   vendor . . . : " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "   renderer . . : " << glGetString(GL_RENDERER) << std::endl;
    return reserved->initFlag;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Free internal components.
 * @return TF
 */
bool ENG_API Eng::Base::free()
{
    // Close open connections or free allocated memory
    reserved->isMainLoopRunning = false;

    // Release bitmap and FreeImage:
    FreeImage_DeInitialise();

    return true;
}

void ENG_API Eng::Base::reshapeCallback(int width, int height)
{
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    //create a perspective matrix with a 45 degree field of view and a near and far plane
    reserved->perspective = glm::perspective(glm::radians(reserved->fovy), (float)width / (float)height, reserved->zNear, reserved->zFar);
    reserved->ortho = glm::ortho(0.0f, (float)width, 0.0f, (float)height, 1.0f, -1.0f);
    //

    if (reserved->isPerspective) {
        glLoadMatrixf(glm::value_ptr(reserved->perspective));
    }
    else {
        glLoadMatrixf(glm::value_ptr(reserved->ortho));
    }
    glLoadMatrixf(glm::value_ptr(reserved->perspective));
    
    glMatrixMode(GL_MODELVIEW);
}

void ENG_API Eng::Base::displayCallback()
{
    Eng::Base& instance = Eng::Base::getInstance();

    instance.clearWindow();

    // Set perpsective matrix:
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(instance.reserved->perspective));
    glMatrixMode(GL_MODELVIEW);

    // Enable Z buffer if it's required
    if (instance.reserved->zBufferFlag)
        Eng::Base::execZBufferSetup();

    //disable texturing
    glLoadMatrixf(glm::value_ptr(instance.reserved->activeCamera->getInverseCameraMat()));
    instance.reserved->list.render(instance.reserved->activeCamera->getInverseCameraMat(), nullptr);
}

void ENG_API Eng::Base::loadScene(std::string pathName)
{
    Node* root = reserved->reader.readFile(pathName.c_str());
    reserved->list.addEntry(root);
}

void ENG_API Eng::Base::setActiveCamera(Camera* camera)
{
    reserved->activeCamera = camera;
}

Eng::Node ENG_API Eng::Base::loadNode(std::string pathName)
{
    Node* _car = reserved->reader.readFile(pathName.c_str());
    Node car = *_car;
    return car;
}

void ENG_API Eng::Base::addEntry(Node node)
{
    Node* _node = new Node(node);
    reserved->list.addEntry(_node);
}

void ENG_API Eng::Base::addNode(Node* node)
{
    reserved->list.addNode(node);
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

Eng::Node ENG_API* Eng::Base::removeNodeByID(int ID)
{   
    Eng::Node* n = reserved->list.removeNodeByID(ID);
    return n;
}

bool ENG_API Eng::Base::clearList() {
    reserved->list.clear();
    return true;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This callback connects the given function handler with the glutKeyboardFunc function.
 * @param func function handler
 * @param key pressed key character
 * @param x mouse x position relative to the window when the key gets pressed
 * @param y mouse y position relative to the window when the key gets pressed
 */
void ENG_API Eng::Base::setKeyboardCallback(void (*func)(unsigned char key, int x, int y)) {
    glutKeyboardFunc(func);
}

void ENG_API Eng::Base::removeObjectPickedCallback() {
    // Disables the generation of mouse callbacks
    glutMouseFunc(NULL);
}

void ENG_API Eng::Base::setObjectPickedCallback(void (*func)(Node* n, bool mousePressed)) {
    static std::function<void(int, int)> lambdaWrapper = [this, func](int x, int y) {
        if (x == -1 && y == -1)
            return func(nullptr, false);

        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glViewport(0, 0, glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));

        glMatrixMode(GL_PROJECTION);
        glLoadMatrixf(glm::value_ptr(reserved->perspective));
        glMatrixMode(GL_MODELVIEW);
        glLoadMatrixf(glm::value_ptr(reserved->activeCamera->getInverseCameraMat()));

        reserved->list.render(reserved->activeCamera->getInverseCameraMat(), (void*)true);


        unsigned char pixel[4];
        glReadPixels(x, glutGet(GLUT_WINDOW_HEIGHT) - y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);

        glEnable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);

        int id = (pixel[0] << 16) | (pixel[1] << 8) | (pixel[2] << 0);
        Node* n = reserved->list.getObjectById(id);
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

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This callback connects the given function handler with the glutSpecialFunc function.
 * @param func function handler
 * @param key pressed key integer
 * @param x mouse x position relative to the window when the key gets pressed
 * @param y mouse y position relative to the window when the key gets pressed
 */
void ENG_API Eng::Base::setSpecialCallback(void (*func)(int key, int x, int y)) {
    glutSpecialFunc(func);
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function sets the frames background color.
 * @param r red rgba color component
 * @param g green rgba color component
 * @param b blue rgba color component
 * @param a alpha rgba color component
 */
void ENG_API Eng::Base::setBackgroundColor(float r, float g, float b, float a) {
    reserved->red = r;
    reserved->green = g;
    reserved->blue = b;
    reserved->alpha = a;
}

void ENG_API Eng::Base::setWindowResizeHandler(void(*func)(int, int))
{
    glutReshapeFunc(func);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function defines if the engine is still running.
 * @return true on running status, false on stop status
 */
bool ENG_API Eng::Base::isRunning() {
    return reserved->isMainLoopRunning;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function clears the contents off the frame leaving the background color.
 */
void ENG_API Eng::Base::clearWindow() {
    // RGBA components
    glClearColor(reserved->red, reserved->green, reserved->blue, reserved->alpha);
    if (reserved->zBufferFlag) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
    else {
        glClear(GL_COLOR_BUFFER_BIT);
    }
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function swaps the buffers to display.
 */
void ENG_API Eng::Base::swapBuffers() {
    glutSwapBuffers();
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function defines if the Z-buffer will be used.
 * @param status boolean that defines useZBuffer's value
 */
void ENG_API Eng::Base::setZBufferUsage(bool status) {
    reserved->zBufferFlag = status;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
* @brief Set whether to prespective projection or ortho.
* @param isPerspective A boolean.
*/
void ENG_API Eng::Base::isPerspective(bool status) {
    reserved->isPerspective = status;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
* @brief Set near plane.
* @param value int of near plane.
*/
void ENG_API Eng::Base::setZNear(int value) {
    reserved->zNear = value;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
* @brief Set far plane.
* @param value int of far plane.
*/
void ENG_API Eng::Base::setZFar(int value) {
    reserved->zFar = value;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
* @brief Set far plane.
* @param value int of far plane.
*/
void ENG_API Eng::Base::setFovy(int value) {
    reserved->fovy = value;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function starts the engine activating the glutMainLoop.
 */
void ENG_API Eng::Base::start() {
    reserved->isMainLoopRunning = true;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function forces a rendering refresh.
 */
void ENG_API Eng::Base::postWindowRedisplay() {
    // Force rendering refresh
    glutPostWindowRedisplay(reserved->windowID);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function sets up the z-buffer.
 */
void ENG_API Eng::Base::execZBufferSetup() {
    glEnable(GL_DEPTH_TEST);
    glClearDepth(1.0f);
    glDepthFunc(GL_LESS);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * This function calls the glutMainLoopEvent (instead of using glutMainLoop that blocks the whole program).
 */
void ENG_API Eng::Base::update() {
    glutMainLoopEvent();
}


void ENG_API Eng::Base::refreshAndSwapBuffers()
{
    glutPostWindowRedisplay(reserved->windowID);
    glutSwapBuffers();
}