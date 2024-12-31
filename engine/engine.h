/**
 * @file		engine.h
 * @brief	Graphics engine main include file
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once


 
 //////////////
 // #INCLUDE //
 //////////////

   // C/C++:
   
    #define GLM_ENABLE_EXPERIMENTAL
    #define GL_TEXTURE_MAX_ANISOTROPY_EXT 0x84FE
    #define GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT 0x84FF
    
    #include <list>
    #include <iostream>
    #include <memory> 
    #include <vector>
    #include <string>
    #include "glm/glm.hpp"
    #include <glm/gtc/type_ptr.hpp>
    #include <glm/gtc/matrix_transform.hpp>
    #include <glm/gtx/string_cast.hpp>
    #include <GL/freeglut.h>
    #include <FreeImage.h>
    #include <fstream>
    #include <sstream>
    #include <stack>
    #include <unordered_map>



/////////////
// VERSION //
/////////////

   // Generic info:
#ifdef _DEBUG
   #define LIB_NAME      "My Graphics Engine v0.1a (debug)"   ///< Library credits
#else
   #define LIB_NAME      "My Graphics Engine v0.1a"   ///< Library credits
#endif
   #define LIB_VERSION   10                           ///< Library version (divide by 10)

   // Export API:
#ifdef _WINDOWS
   // Specifies i/o linkage (VC++ spec):
   #ifdef ENGINE_EXPORTS
      #define ENG_API __declspec(dllexport)
   #else
      #define ENG_API __declspec(dllimport)
   #endif      

   // Get rid of annoying warnings:
   #pragma warning(disable : 4251) 
#else // Under linux
   #define ENG_API
#endif



///////////////
// NAMESPACE //
///////////////

namespace Eng {

 //////////////
 // #INCLUDE //
 //////////////   

#include "camera.h"
#include "light.h"
#include "pointLight.h"
#include "spotLight.h"
#include "directionalLight.h"
#include "material.h"
#include "mesh.h"
#include "node.h"
#include "object.h"
#include "texture.h"
#include "vertex.h"
#include "scene.h"

    void displayCallback();
    void reshapeCallback(int, int);
    void keyboardCallback(unsigned char, int, int);
    void specialCallback(int, int, int);
    void closeCallback();

///////////////////////
// MAIN ENGINE CLASS //
///////////////////////

/**
 * @brief Base engine main class. This class is a singleton.
 */
class ENG_API Base final
{
//////////
public: //
//////////	      

   // Const/dest:
   Base(Base const &) = delete;
   ~Base();

   // Operators:
   void operator=(Base const &) = delete;

   // Singleton:
   static Base &getInstance();

   // Init/free:
   bool init();
   bool free();   

   void renderScene();
   void loadScene(const std::string&);

   void setActiveCamera(Eng::Camera*);
   Eng::Camera* getActiveCamera(void) const;

   void run(void);
   void requestExit(void);

///////////
private: //
///////////	

   // Reserved:
   struct Reserved;
   std::unique_ptr<Reserved> m_reserved;

   // Const/dest:
   Base();
   ~Base();

   bool initOpenGL();
   void freeOpenGL();
   void registerCallBacks() const;
   void calculateFPS();

   Eng::Node* m_rootNode;
   void traverseAndAddToRenderList(const Node* node);

   Eng::Camera* m_activeCamera;

   bool m_exitFlag;
   int m_windowID;

   int m_frameCount;
   float m_fps;
   float m_lastFpsUpdateTime;
};

}; // end of namespace Eng::

