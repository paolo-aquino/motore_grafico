/**
 * @file		engine.h
 * @brief	Graphics engine main include file
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */

#pragma once

 //////////////
 // #INCLUDE ///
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
    #include <algorithm>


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
    #include "ovoReader.h"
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
        bool init(const char* title = "Window", int width = 640, int height = 480, int argc = 1, char** argv = nullptr);
        bool free();

        // Other functions
        /**
         * @brief Set whether to use Z-buffer for rendering.
         * @param useZBuffer A boolean indicating whether to use Z-buffer.
         */
        void setZBufferUsage(bool useZBuffer);

        /**
         * @brief Set whether to prespective projection or ortho.
         * @param isPerspective A boolean.
         */
        void isPerspective(bool isPerspective);

        /**
        * @brief Set near plane.
        * @param value int of near plane.
        */
        void setZNear(int value);

        /**
        * @brief Set far plane.
        * @param value int of far plane.
        */
        void setZFar(int value);

        /**
        * @brief Set feald of view in degree.
        * @param value int of view in degree.
        */
        void setFovy(int value);

        /**
         * @brief Set the background color of the graphical window.
         * @param r Red component of the background color.
         * @param g Green component of the background color.
         * @param b Blue component of the background color.
         * @param a Alpha component of the background color.
         */
        void setBackgroundColor(float r, float g, float b, float a);

        /**
         * @brief Set the window resize handler function.
         * @param func The function to be called when the window is resized.
         */
        void setWindowResizeHandler(void (*func)(int, int));

        /**
         * @brief Check if the graphical engine is running.
         * @return A boolean indicating whether the engine is running.
         */
        bool isRunning();

        /**
         * @brief Clear the graphical window.
         */
        void clearWindow();

        /**
         * @brief Swap the front and back buffers of the graphical window.
         */
        void swapBuffers();

        /**
         * @brief Start the main loop of the graphical engine.
         */
        void start();

        /**
         * @brief Callback function for reshaping the graphical window.
         * @param width The new width of the window.
         * @param height The new height of the window.
         */
        void reshapeCallback(int width, int height);

        /**
         * @brief Force redisplay of the window.
         */
        void postWindowRedisplay();

        /**
         * @brief Update the graphical engine.
         */
        void update();


        /**
         * @brief Refresh and swap buffers of the graphical window.
         */
        void refreshAndSwapBuffers();

        // Keyboard handling
        /**
         * @brief Set the keyboard callback function.
         * @param func The function to be called on keyboard input.
         */
        void setKeyboardCallback(void (*func)(unsigned char, int, int));

        /**
         * @brief Set the special key callback function.
         * @param func The function to be called on special key input.
         */
        void setSpecialCallback(void (*func)(int, int, int));

        // Mouse handling
        /**
         * @brief Remove the object picked callback function.
         */
        void removeObjectPickedCallback();

        /**
         * @brief Set the object picked callback function.
         * @param func The function to be called when an object is picked.
         */
        void setObjectPickedCallback(void (*func)(Node*, bool));

        // CLIENT FUNCTIONS

        // Scene
        /**
         * @brief Load a scene from a file.
         * @param sceneFile The file path of the scene to load.
         */
        void loadScene(std::string sceneFile);

        // Cameras
        /**
         * @brief Set the active camera.
         * @param index The index of the camera to set as active.
         */
        void setActiveCamera(Camera* camera);

        // Node
        /**
         * @brief Load a node from a file.
         * @param nodeFile The file path of the node to load.
         * @return The loaded Node.
         */
        Node loadNode(std::string nodeFile);

        /**
         * @brief Add a Node to the graphical engine.
         * @param node The Node to add.
         */
        void addEntry(Node node);

        /**
        * @brief Add child of a Node to the graphical engine.
        * @param node pointer of The Node to add, not itsel.
        */
        void addNode(Node* node);

        // Write on screen
        /**
         * @brief Write text on the screen.
         * @param text The text to write.
         * @param coord The position on the screen to write the text.
         * @param color The color of the text.
         */
        void writeOnScreen(std::string text, glm::vec3 color, glm::vec2 coord, int textType);

        // Timer
        /**
         * @brief Start a timer.
         * @param func The function to be called when the timer expires.
         * @param duration The duration of the timer in milliseconds.
         */
        void startTimer(void (*func)(int), int duration);

        // List
        /**
         * @brief Get the List associated with the graphical engine.
         * @return A pointer to the List.
         */
        List* getList();

        /**
        * @brief Remove from the rendering list the node with the given id.
        * @return return the removed Node*.
        */
        Node* removeNodeByID(int ID);

        /**
         * @brief Clear the List associated with the graphical engine.
         * @return A boolean indicating the success of clearing the List.
         */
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
