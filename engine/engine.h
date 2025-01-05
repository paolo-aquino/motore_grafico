/** 
 * @file		engine.h
 * @brief	Graphics engine main include file
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once
#pragma warning(disable : 4996)



 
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
    #include <map>
    #include <string>
    #include "glm/glm.hpp"
    #include <glm/gtc/type_ptr.hpp>
    #include <glm/gtc/matrix_transform.hpp>
    #include <glm/gtx/string_cast.hpp>
    #include <glm/gtc/packing.hpp>
    #include <GL/freeglut.h>
    #include <FreeImage.h>
    #include <fstream>
    #include <sstream>



    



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

   #define SEPARATOR "\\"

   // Get rid of annoying warnings:
   #pragma warning(disable : 4251) 
#else // Under linux
   #define ENG_API
   #define SEPARATOR "/"
#endif



///////////////
// NAMESPACE //
///////////////

namespace Eng {

 //////////////
 // #INCLUDE //
 //////////////   

#include "vertex.h"
#include "object.h"
#include "texture.h"
#include "node.h"
#include "list.h"
#include "material.h"
#include "mesh.h"
#include "camera.h"
#include "light.h"
#include "shadow.h"
#include "pointLight.h"
#include "spotLight.h"
#include "directionalLight.h"
#include "ovoreader.h"
#include "ovLight.h"
#include "ovMesh.h"
#include "ovObject.h"






   // You can subinclude here other headers of your engine...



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

    //Callback functions
   void displayCallback();                 //-> FreeGLUT display callback
   void reshapeCallback(int width, int height); //-> FreeGLUT reshape callback
   void keyboardCallback(unsigned char key, int x, int y); //-> FreeGLUT keyboard callback
   void specialCallback(int key, int x, int y); //-> FreeGLUT special keyboard callback
   void closeCallback();                   //-> FreeGLUT close callback
   void setActiveCamera(Camera camera);

///////////
private: //
///////////	
   // Reserved:
   struct Reserved;
   std::unique_ptr<Reserved> reserved;


   // Const/dest:
   Base();

   void registerCallbacks();
};

}; // end of namespace Eng::

