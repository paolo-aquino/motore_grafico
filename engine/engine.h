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
   #define LIB_NAME      "My Graphics Engine v0.1a (debug)"     ///< Library credits
#else
   #define LIB_NAME      "My Graphics Engine v0.1a"             ///< Library credits
#endif
   #define LIB_VERSION   10                                     ///< Library version (divide by 10)

   // Export API:
#ifdef _WINDOWS
    #include <Windows.h>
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
        Base(Base const&) = delete;
        ~Base();

        // Operators:
        void operator=(Base const&) = delete;

        // Singleton:
        static Base& getInstance();

        // Init/free:
        bool init();
        bool free();

        void setZBufferUsage(bool useZBuffer);
        void setBackgroundColor(float r, float g, float b, float a);
        void setWindowResizeHandler(void (*func)(int, int));
        bool isRunning();
        void clearWindow();
        void swapBuffers();
        void start();
        void reshapeCallback(int width, int height);
        void postWindowRedisplay();
        void update();
        void executeTests();
        void refreshAndSwapBuffers();
        void setKeyboardCallback(void (*func)(unsigned char, int, int));
        void setSpecialCallback(void (*func)(int, int, int));
        void removeObjectPickedCallback();
        void setClickedObjectCallback(void (*func)(std::shared_ptr<Node>, bool));
        std::shared_ptr<Eng::Node> loadScene(std::string sceneFile);
        void setActiveCamera(Camera camera);
        void addCamera(std::shared_ptr<Camera> camera);
        Node loadNode(std::string nodeFile);
        void addNode(std::shared_ptr<Node> node);
        void writeOnScreen(std::string text, glm::vec3 color, glm::vec2 coord, int textType);
        void startTimer(void (*func)(int), int duration);
        List* getList();
        bool clearList();

    ///////////
    private: //
    ///////////	

        // Reserved:
        struct Reserved;
        std::unique_ptr<Reserved> reserved;

        // Const/dest:
        Base();

        static void displayCallback();
        static void execZBufferSetup();
    };


}; // end of namespace Eng::