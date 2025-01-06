/**
 * @file		main.cpp
 * @brief	Client application (that uses the graphics engine)
 *
 * @author	Paolo Aquino (C) SUPSI [paolocesar.aquinoonofre@student.supsi.ch]
 * @author	Alex Petralli (C) SUPSI [alex.petralli@student.supsi.ch]
 */



//////////////
// #INCLUDE //
//////////////

	// C/C++:
	#include <iostream>
	#include <fstream>

	// Library header:
	#include "main.h"
	#include "engine.h"
	
	#include "move.h"
	#include "position.h"
	
	//GLM
	#define GLM_ENABLE_EXPERIMENTAL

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
	static int fc;
	static int fps;

	//Selected Pices
	static std::shared_ptr<Eng::Node> selectedObject = nullptr; //std::shared_ptr<Eng::Node> nodo
	static glm::mat4 pastPositionMatrix = glm::mat4(1.0f);
	static glm::mat4 nextPositionMatrix = glm::mat4(1.0f);
	static Position pastPosition;
	static Position currentPosition;
	static Position nextPosition;
	static bool isMoving = false;

		//Blinking
		static glm::vec4 lastObjectEmission;
		static bool blinkerTimerStarted = false;
		static bool blinking = false;
		static float range = .5f;
		static float step = .01f;
		static float blinkStep = 0.0f;
		static bool blink = false;

	//CAMERAS
	static Camera camera1("camera1");
	static Camera camera2("camera2");
	static Camera camera3("camera3");

	//LIGHTS
	static PointLight pointLight1("pointLight1"); //const std::string name, const unsigned int lightNumber, const glm::vec4 ambient, const glm::vec4 diffuse, const glm::vec4 specular, const float cutOff = 180.0f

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
					//x				//y
	static int board[BOARD_SIZE][BOARD_SIZE] = {
		{ WHITE_ROOK, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_ROOK },
		{ WHITE_KNIGHT, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_KNIGHT },
		{ WHITE_BISHOP, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_BISHOP },
		{ WHITE_QUEEN, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_QUEEN },
		{ WHITE_KING, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_KING },
		{ WHITE_BISHOP, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_BISHOP },
		{ WHITE_KNIGHT, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_KNIGHT },
		{ WHITE_ROOK, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_ROOK }
	};

	// Node matrix for chessboard pieces
	static std::shared_ptr<Eng::Node> nodeMatrix[BOARD_SIZE][BOARD_SIZE] = { nullptr };
	
	// Models for each piece type
	const std::string PIECE_MODELS[] = {
		"", "king.ovo", "queen.ovo", "rook.ovo", "bishop.ovo", "knight.ovo", "pawn.ovo"
	};



////////////////////
// INITIALIZATION //
////////////////////
#pragma region Inizialization

	void init(Eng::Base& eng) {
		eng.init();

		eng.setKeyboardCallback(keyboardCallback);
		eng.setWindowResizeHandler(handleWindowResize);
		eng.setSpecialCallback(specialCallback);
		eng.setClickedObjectCallback(getClickedObject);

		eng.start();
	}


	void loadScene() {
		// Create the root node
		auto sceneNode = std::make_shared<Eng::Node>("Root Node");

		sceneNode->addChild(pointLight1);

		// Load the chessboard and its pieces
		loadChessBoard(sceneNode);

		// Add the root node to the engine
		eng.addNode(sceneNode);
	}

	void loadChessBoard(std::shared_ptr<Eng::Node>& root) {
		// Create the chessboard node
		auto chessboardNode = std::make_shared<Eng::Node>("Chessboard");

		// Load the chessboard model
		std::string chessboardModelPath = ".." + getSeparator() + "scene" + getSeparator() + "chessboard.ovo";
		auto chessboardMesh = eng.loadNode(chessboardModelPath);
		chessboardNode->addChild(chessboardMesh);

		// Position the chessboard
			// Apply transformation matrix: translation, rotation, scaling
		glm::mat4 transform = glm::mat4(1.0f);
		transform = glm::translate(transform, glm::vec3(0.0f, 0.0f, 0.0f)); // Translation
		transform = glm::rotate(transform, glm::radians(0.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // Rotation
		transform = glm::scale(transform, glm::vec3(1.0f, 1.0f, 1.0f)); // Scaling

		// Set the transformation matrix to the local matrix
		chessboardNode->setLocalMatrix(transform);

		// Add the chessboard pieces
		loadChessPieces(chessboardNode);

		// Attach the chessboard to the root node
		root->addChild(chessboardNode);
	}

	void loadChessPieces(std::shared_ptr<Eng::Node>& chessboard) {
		// Helper function to load a single piece
		auto loadPiece = [&](const std::string& modelName, int row, int col, int pieceType) {
			// Compute the model path
			std::string pieceModelPath = ".." + getSeparator() + "scene" + getSeparator() + modelName;

			// Load the piece node
			auto pieceNode = eng.loadNode(pieceModelPath);

			// Apply transformation matrix: translation, rotation, scaling
			glm::mat4 transform = glm::mat4(1.0f);
			transform = glm::translate(transform, OFFSET_CHESSBOARD_PICES + glm::vec3(col * TILE_SIZE, 0.0f, row * TILE_SIZE)); // Translation
			transform = glm::rotate(transform, glm::radians(0.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // Rotation
			transform = glm::scale(transform, glm::vec3(1.0f, 1.0f, 1.0f)); // Scaling

			// Set the transformation matrix to the local matrix
			pieceNode->setLocalMatrix(transform);

			// Add the piece as a child of the chessboard
			chessboard->addChild(pieceNode);
			};

		// Loop through the board and load each piece
		for (int row = 0; row < BOARD_SIZE; ++row) {
			for (int col = 0; col < BOARD_SIZE; ++col) {
				int pieceType = board[row][col];
				if (pieceType != EMPTY) {
					int absPieceType = std::abs(pieceType);
					std::string modelName = PIECE_MODELS[absPieceType];

					if (!modelName.empty()) {
						loadPiece(modelName, row, col, pieceType);
					}
				}
			}
		}
	}

	void loadChessPieces() {
		// Helper function to load a piece
		auto loadPiece = [](const std::string& modelName, int row, int col, int pieceType) {
			std::string path = ".." + getSeparator() + "scene" + getSeparator() + modelName;
			Node piece = eng.loadNode(path);

			// Set the piece's position on the board
			glm::mat4 transform = glm::mat4(1.0f);
			transform = glm::translate(transform, OFFSET_CHESSBOARD_PICES + glm::vec3(col, 0.0f, row));
			piece.getChildAt(0)->setLocalMatrix(transform);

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
#pragma endregion






	////////////////////////
	// CALLBACK FUNCTIONS //
	////////////////////////
#pragma region Callback functions
	void specialCallback(int key, int x, int y) {
	}

	void getClickedObject(std::shared_ptr<Eng::Node> n, bool mousePressed) {
		if (n != nullptr && mousePressed) {
			Position p = isNodeOnChessboard(n->getID());
			if (p != Position(-1, -1)) {
				pastPosition = p;
				currentPosition = p;
				pastPositionMatrix = n->getLocalMatrix();
				
				std::shared_ptr<Eng::Mesh> mesh = std::dynamic_pointer_cast<Eng::Mesh>(n);

				if (selectedObject != nullptr) {
					if (mesh) {

						mesh->getMaterial()->setEmission(lastObjectEmission);
					}
					else {
						// Failed to cast
						std::cout << "The node is not of type Mesh." << std::endl;
					}
				}

				lastObjectEmission = mesh->getMaterial()->getEmission();
				selectedObject = n;

				// Start blinker timer if it isn't already running
				if (!blinkerTimerStarted) {
					eng.startTimer(updateBlinking, 10);
					blinkerTimerStarted = true;
					blinking = true;
				}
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
		case 8: // ASCII code for Backspace
			undo();
			break;
		case 'n':
			break;
		}
	}
#pragma endregion

	/////////////////////
	// MOVEMENT LOGIC //
	/////////////////////
	
	void moveUp() { //+z world coordinates, +y chessboard coordinate
		isMoving = true;
		if (currentPosition.y + 1 < BOARD_SIZE) {
			currentPosition.y = currentPosition.y + 1;
			selectedObject->setLocalMatrix( glm::translate(selectedObject->getLocalMatrix(), glm::vec3(0.0f, 0.0f, 1.0f * TILE_SIZE)));
		}
	}

	void moveDown() { //-z world coordinates, -y chessboard coordinate
		isMoving = true;
		if (currentPosition.y - 1 >= 0) {
			currentPosition.y = currentPosition.y - 1;
			selectedObject->setLocalMatrix(glm::translate(selectedObject->getLocalMatrix(), glm::vec3(0.0f, 0.0f, -1.0f * TILE_SIZE)));
		}
	}

	void moveLeft() { //+x world coordinates, +x chessboard coordinate
		isMoving = true;
		if (currentPosition.x + 1 < BOARD_SIZE) {
			currentPosition.x = currentPosition.x + 1;
			selectedObject->setLocalMatrix(glm::translate(selectedObject->getLocalMatrix(), glm::vec3(1.0f * TILE_SIZE, 0.0f, 0.0f)));
		}
	}

	void moveRight() { //-x world coordinates, -x chessboard coordinate
		isMoving = true;
		if (currentPosition.x - 1 >0) {
			currentPosition.x = currentPosition.x - 1;
			selectedObject->setLocalMatrix(glm::translate(selectedObject->getLocalMatrix(), glm::vec3(-1.0f * TILE_SIZE, 0.0f, 0.0f)));
		}
	}
	
	void acceptMove() {
		if (isMoving) {
			nextPosition.x = currentPosition.x; nextPosition.y = currentPosition.y;

			int t_int = board[pastPosition.x][pastPosition.y];
			board[pastPosition.x][pastPosition.y] = EMPTY;
			board[nextPosition.x][nextPosition.y] = t_int;

			std::shared_ptr<Eng::Node> objectToRemove = nodeMatrix[nextPosition.x][nextPosition.y];
			nodeMatrix[pastPosition.x][pastPosition.y] = nullptr;
			nodeMatrix[nextPosition.x][nextPosition.y] = selectedObject;
			
			objectToRemove->getParent()->removeChild(objectToRemove);

			isMoving = false;
		}

		pastPosition = Position(0, 0);
		currentPosition = Position(0, 0);
		nextPosition = Position(0, 0);
		selectedObject = nullptr;
		blinking = false;
	}
	void cancel() {
		selectedObject->setLocalMatrix(pastPositionMatrix);
		pastPosition = Position(0, 0);
		currentPosition = Position(0, 0);
		nextPosition = Position(0, 0);
		selectedObject = nullptr;
		blinking = false;
	}


	/////////////////////
	// HELPER FUNCTION //
	/////////////////////
#pragma region HELPER FUNCTION
	Position isNodeOnChessboard(int id) {
		for (int row = 0; row < BOARD_SIZE; row++) {
			for (int col = 0; col < BOARD_SIZE; col++) {
				if (nodeMatrix[row][col] != nullptr && nodeMatrix[row][col]->getID() == id) {
					return Position(row, col);
				}
			}
		}
		return Position(-1,-1); // Return invalid position if not found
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
		eng.startTimer(updateFPS, 1000);
	}
	#pragma region Blinking
	void blinkLight(int value) {

		static bool blink = false;
		static Mesh* lamp_parent = (Mesh*)(eng.getList()->getObject(1)->getParent());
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
		eng.startTimer(blinkLight, random);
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
		if (blinking) {
			makeObjectBlink(selectedObject);
			eng.startTimer(updateBlinking, 10);
		}
		else {
			blinkerTimerStarted = false;
		}

	}
	#pragma endregion

	
#pragma endregion

	



//////////
// MAIN //
//////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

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

   while (eng.isRunning()) {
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

   return 0;
}



