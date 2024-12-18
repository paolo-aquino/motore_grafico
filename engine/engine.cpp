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