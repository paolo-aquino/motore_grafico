/**
 * @file		main.cpp
 * @brief	Client application (that uses the graphics engine)
 *
 * @author	Achille Peternier (C) SUPSI [achille.peternier@supsi.ch] << change this to your group members
 */



//////////////
// #INCLUDE //
//////////////

	// C/C++:
	#include <iostream>
	#include <fstream>
	#include <glm/gtx/string_cast.hpp>

	// Library header:
	#include "main.h"
	#include "engine.h"
	#include "node.h"
	#include <mesh.h>
	#include <light.h>
	#include <node.h>
	#include <camera.h>

	#include "position.h"

	// C/C++:
	#include <iostream>

	//GLM
	#define GLM_ENABLE_EXPERIMENTAL
	#include <glm\glm.hpp>
	#include <glm\gtx/string_cast.hpp>

using namespace Eng;
///////////////
// VARIABLES //
///////////////
	
	static bool EXIT = false;
	static Base& eng;

	// Initial window sizes
	static int width = 640;
	static int height = 480;

	// Fps calculation
	int fc;
	int fps;
	int numberOfMoves = 0;

	//Selected Pices
	static Node* selectedObject = nullptr;
	static Position pastPosition();
	static Position nextPosition();


	//CAMERAS
	static Camera camera1("camera1");
	static Camera camera2("camera2");
	static Camera camera3("camera3");

	//LIGHTS

	//BOARD
	
	// Define the initial positions for chess pieces on an 8x8 board
	const int BOARD_SIZE = 8;

	const int TILE_SIZE = 10;

	const int EMPTY = 0;
	const int WHITE_KING = 1, WHITE_QUEEN = 2, WHITE_ROOK = 3, WHITE_BISHOP = 4, WHITE_KNIGHT = 5, WHITE_PAWN = 6;
	const int BLACK_KING = -1, BLACK_QUEEN = -2, BLACK_ROOK = -3, BLACK_BISHOP = -4, BLACK_KNIGHT = -5, BLACK_PAWN = -6;
	
	// Offset vector for chessboard positioning
	static const glm::vec3 OFFSET_CHESSBOARD_PICES{ -4.0f, 0.0f, -4.0f };
	
	// Matrix for chessboard positions (0 = empty, positive numbers = white, negative numbers = black)
	static int board[BOARD_SIZE ][BOARD_SIZE ] = {
		{ WHITE_ROOK, WHITE_KNIGHT, WHITE_BISHOP, WHITE_QUEEN, WHITE_KING, WHITE_BISHOP, WHITE_KNIGHT, WHITE_ROOK},
		{ WHITE_PAWN, WHITE_PAWN, WHITE_PAWN, WHITE_PAWN, WHITE_PAWN, WHITE_PAWN, WHITE_PAWN, WHITE_PAWN},
		{ EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
		{ EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
		{ EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
		{ EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
		{ BLACK_PAWN, BLACK_PAWN, BLACK_PAWN, BLACK_PAWN, BLACK_PAWN, BLACK_PAWN, BLACK_PAWN, BLACK_PAWN},
		{ BLACK_ROOK, BLACK_KNIGHT, BLACK_BISHOP, BLACK_QUEEN, BLACK_KING, BLACK_BISHOP, BLACK_KNIGHT, BLACK_ROOK}
	};

	// Node matrix for chessboard pieces
	static Node* nodeMatrix[BOARD_SIZE][BOARD_SIZE] = { nullptr };
	
	// Models for each piece type
	const std::string PIECE_MODELS[] = {
		"", "king.ovo", "queen.ovo", "rook.ovo", "bishop.ovo", "knight.ovo", "pawn.ovo"
	};



////////////////////
// INITIALIZATION //
////////////////////
	void init(Eng::Base &eng) {
		eng.init();
		/*
		Eng::setKeyboardCallback(keyboardCallback);
		Eng::setWindowResizeHandler(handleWindowResize);
		Eng::setSpecialCallback(specialCallback);
		Eng::setObjectPickedCallback(getPickedObject);
		*/
		//eng.start();
	}
	void loadChessPieces() {
		// Helper function to load a piece
		auto loadPiece = [](const std::string& modelName, int row, int col, int pieceType) {
			std::string path = ".." + getSeparator() + "scene" + getSeparator() + modelName;
			Node piece = eng.loadNode(path);

			// Set the piece's position on the board
			glm::mat4 transform = glm::mat4(1.0f);
			transform = glm::translate(transform, OFFSET_CHESSBOARD_PICES + glm::vec3(col, 0.0f, row));
			piece.getChildAt(0)->setTransform(transform);

			// Add the piece to the engine
			eng.addNode(piece);
			};

		// Loop through the board matrix and load pieces
		for (int row = 0; row < BOARD_SIZE; row++) {
			for (int col = 0; col < BOARD_SIZE; col++) {
				int pieceType = board[row][col];
				if (pieceType != EMPTY) {
					int absPieceType = std::abs(pieceType);
					loadPiece(PIECE_MODELS[absPieceType], row, col, pieceType);
				}
			}
		}
	}





	///////////////////////
	// CALLBACK FUNCTION //
	///////////////////////

	void getPickedObject(Node* n, bool mousePressed) {
		if (n != nullptr && mousePressed) {

			if (pickedObject != nullptr) {
				((Mesh*)pickedObject)->getMaterial()->setEmission(lastObjectEmission);
			}
			lastObjectEmission = ((Mesh*)n)->getMaterial()->getEmission();
			pickedObject = n;

			// Start blinker timer if it isn't already running
			if (!blinkerTimerStarted) {
				Engine::startTimer(updateBlinking, 10);
				blinkerTimerStarted = true;
			}
		}
	}

	void keyboardCallback(unsigned char key, int x, int y) {
		switch (key) {
		case '1':
			eng.setActiveCamera(camera1);
			break;
		case '2':
			eng.setActiveCamera(camera2);
			break;
		case '3':
			eng.setActiveCamera(camera3);
			break;
		case 'w':
			moveUp();
			break;
		case 's':
			moveDown();
			break;
		case 'a':
			moveLeft();
			break;
		case 'd':
			moveRight();
			break;
		case ' ': // Spacebar key
			acceptMove();
			break;
		case 27: // ESC key ASCII code
			EXIT = true;
			break;
		case 'n':
			break;
		}
	}


	/////////////////////
	// MOVEMENT LOGIC //
	/////////////////////
	
	void moveUp() { //-z
		
	}

	void moveDown() { //+z
		
	}

	void moveLeft() { //-x
		
	}

	void moveRight() { //+x
		
	}
	
	void acceptMove() {

	}


	/////////////////////
	// HELPER FUNCTION //
	/////////////////////
#pragma region HELPER FUNCTION
	Position isNodeOnChessboard(int id) {
		for (int row = 0; row < BOARD_SIZE; row++) {
			for (int col = 0; col < BOARD_SIZE; col++) {
				if (nodeMatrix[row][col] != nullptr && nodeMatrix[row][col]->getId() == id) {
					return Position(row, col);
				}
			}
		}
		return Position(); // Return invalid position if not found
	}
	void handleWindowResize(int w, int h) {
		width = w;
		height = h;
		//::reshapeCallback(w, h);
	}
	std::string getSeparator() {
#ifdef _WIN32
		return "\\";
#else
		return "/";
#endif
	}
	void updateFPS(int value) {
		fps = fc;
		fc = 0;
		Engine::startTimer(updateFPS, 1000);
	}
	void blinkLight(int value) {

		static bool blink = false;
		static Mesh* lamp_parent = (Mesh*)(Engine::getList()->getObject(1)->getParent());
		static Light* light = (Light*)(lamp_parent)->getChildren().at(0);
		static Mesh* light_bulbe = (Mesh*)(lamp_parent)->getChildren().at(1);
		static glm::vec4 light_bulbe_emission = light_bulbe->getMaterial()->getEmission();

		if (blink) {
			light->setIntensity(0.0f);
			light_bulbe->getMaterial()->setEmission(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
			blink = false;
		}
		else {
			light->setIntensity(7.0f);
			light_bulbe->getMaterial()->setEmission(light_bulbe_emission);
			blink = true;
		}

		//random between 0.5 and 3 seconds
		int random = rand() % 2500 + 500;
		Engine::startTimer(blinkLight, random);
	}

	void makeObjectBlink(Node* obj) {

		step = 0.01f;
		if (blink) {
			blinkStep += step;
			if (blinkStep > range)
				blink = false;
		}
		else {
			blinkStep -= step;
			if (blinkStep < 0.0f)
				blink = true;
		}

		((Mesh*)obj)->getMaterial()->setEmission(glm::vec4(blinkStep, blinkStep, blinkStep, 1.0f));
	}

	void updateBlinking(int value) {
		makeObjectBlink(pickedObject);
		eng.startTimer(updateBlinking, 10);
	}
#pragma endregion

	



//////////
// MAIN //
//////////

/**
 * Application entry point.
 * @param argc number of command-line arguments passed
 * @param argv array containing up to argc passed arguments
 * @return error code (0 on success, error code otherwise)
 */
int main(int argc, char *argv[])
{	
   // Credits:
   std::cout << "Client application Chess: Paolo Aquino, Alex Petralli (C) SUPSI" << std::endl;
   std::cout << std::endl;

   // Init engine:
   eng = Eng::Base::getInstance();
   init(eng); 

   while (Engine::isRunning()) {
	   eng.update();

	   eng.writeOnScreen("Commands:", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(10.0f, height - 15.0f), 6);
	   eng.writeOnScreen("[1]: Top view", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 30.0f), 6);
	   eng.writeOnScreen("[2]: White view", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 45.0f), 6);
	   eng.writeOnScreen("[3]: Nlack view", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 60.0f), 6);
	   eng.writeOnScreen("[WASD]: Move selected piece", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - 75.0f), 6);

	   eng.writeOnScreen("FPS: " + std::to_string(fps), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(10.0f, height - 105.0f), 6);

	   eng.refreshAndSwapBuffers();
	   fc++;
   }



   // Release engine:
   eng.free();

   // Done:
   std::cout << "\n[application terminated]" << std::endl;

   //vec3 print
   glm::vec3 a(1.0f, 0.0f, 0.0f);
   std::cout << glm::to_string(a) << std::endl;
   return 0;
}



