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
	#include <regex>
	#include <filesystem>

	// Library header:
	#include "main.h"
	#include "engine.h"
	
	#include "move.h"
	#include "position.h"
	
	//GLM
	#define GLM_ENABLE_EXPERIMENTAL

using namespace Eng;
////////////////////////
// DECLARING FUNCTION //
////////////////////////
#pragma region Declaring Function
	// Method to parse the cell name (e.g., "Cell_A_1") and return a Position object
Position parseCellName(const std::string& cellName);

// Method to determine if a node is on the chessboard based on its ID
Position isNodeOnChessboard(int id);

// Callback for handling keyboard input
void keyboardCallback(unsigned char key, int x, int y);

// Callback for handling special keyboard input
void specialCallback(int key, int x, int y);

// Callback for handling window resize events
void handleWindowResize(int w, int h);

// Method to get the clicked object on the chessboard
void getClickedObject(std::shared_ptr<Eng::Node> n, bool mousePressed);

// Method to traverse the scene graph and add nodes to the node matrix
void traverseAndAddToNodeMatrix(std::shared_ptr<Node> node);

// Methods for moving chess pieces
void moveUp();
void moveDown();
void moveLeft();
void moveRight();

// Method for updating blinking effect
void updateBlinking(int value);

// Helper method to update object emission for blinking
void makeObjectBlink(std::shared_ptr<Eng::Node> obj);

// Method to handle chess piece movement acceptance
void acceptMove();

// Method to cancel chess piece movement
void cancel();

void terminateApp();

// Timer-based method to handle camera rotation
void rotateCamera(int value);

// Method for light blinking effect
void blinkLight(int value);

// Method to update FPS counter
void updateFPS(int value);

std::string  getSeparator();

void loadScene();

#pragma endregion


///////////////
// VARIABLES //
///////////////
	static bool EXIT = false;
	Base& eng = Eng::Base::getInstance();
	static std::string scenePath = ".." + getSeparator() + "demo" + getSeparator() + "windows"+getSeparator() + "chess" + getSeparator() + "scene.ovo";
	static std::shared_ptr<Node> sceneNode;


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
	static Camera camera4("camera4");

	const float cameraPosition[4][6] = {
		//float x, float y, float z, float rx, float ry, float rz
		{0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
		{0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
		{0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
		{0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}
	};


	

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
					//x-a,b,c,d,e,f,g,h				//y-1,2,3,4,5,6,7,8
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

	//


	// Node matrix for chessboard pieces //0 cell 1 pieces
	static std::shared_ptr<Eng::Node> nodeMatrix[BOARD_SIZE][BOARD_SIZE][2] = {nullptr};
	
	// Models for each piece type
	const std::string PIECE_NAME[] = {
		 "white_king", "white_queen", "white_rook_1","white_rook_2", "white_knight_1", "white_knight_2","white_bishop_1", "white_bishop_2",
		  "white_pawn_1", "white_pawn_2", "white_pawn_3", "white_pawn_4", "white_pawn_5", "white_pawn_6", "white_pawn_7", "white_pawn_8",
		 "black_king", "black_queen", "black_rook_1", "black_rook_2", "black_knight_1", "black_knight_2", "black_bishop_1", "black_bishop_2",
		  "black_pawn_1", "black_pawn_2", "black_pawn_3", "black_pawn_4", "black_pawn_5", "black_pawn_6", "black_pawn_7", "black_pawn_8"
	};
	// Models for each piece type
	const Position PIECE_STARTING_POSITION[] = {
		Position(3,0), Position(4,0), Position(0,0), Position(7,0), Position(1,0), Position(6,0), Position(2,0), Position(5,0),
		Position(0,1), Position(1,1), Position(2,1), Position(3,1), Position(4,1), Position(5,1), Position(6,1), Position(7,1),

		Position(3,7), Position(4,7), Position(0,7), Position(7,7), Position(1,7), Position(6,7), Position(2,7), Position(5,7),
		Position(0,6), Position(1,6), Position(2,6), Position(3,6), Position(4,6), Position(5,6), Position(6,6), Position(7,6)
		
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

		loadScene();
		

		camera1.setUserLocalMatrix(	cameraPosition[0][0], cameraPosition[0][1], cameraPosition[0][2], 
									cameraPosition[0][3], cameraPosition[0][4], cameraPosition[0][5]);	

		camera2.setUserLocalMatrix(	cameraPosition[1][0], cameraPosition[1][1], cameraPosition[1][2], 
									cameraPosition[1][3], cameraPosition[1][4], cameraPosition[1][5]);	

		camera3.setUserLocalMatrix(	cameraPosition[2][0], cameraPosition[2][1], cameraPosition[2][2], 
									cameraPosition[2][3], cameraPosition[2][4], cameraPosition[2][5]);	

		camera4.setUserLocalMatrix(	cameraPosition[3][0], cameraPosition[3][1], cameraPosition[3][2], 
									cameraPosition[3][3], cameraPosition[3][4], cameraPosition[3][5]);	
		
		eng.setActiveCamera(camera1);
		
		eng.start();
	}


	void loadScene() {
		std::cout << "File exist: "<< std::filesystem::exists(scenePath) << std::endl;

		// Load the chessboard and its pieces
		sceneNode = eng.loadScene(scenePath);

		// Recursively traverse the scene graph and populate the node matrix
		traverseAndAddToNodeMatrix(sceneNode);

		// Add the root node to the engine
		eng.addNode(sceneNode);
	}

	void traverseAndAddToNodeMatrix(std::shared_ptr<Node> node) {
		if (!node) return;

		// Check if the node is of type Node or Mesh
		if (std::dynamic_pointer_cast<Eng::Node>(node) && std::dynamic_pointer_cast<Eng::Mesh>(node)) {
			// Check if the node matches any of the piece names
			std::string nodeName = node->getName();
			for (size_t i = 0; i < PIECE_NAME->size() ; ++i) { //sizeof(PIECE_NAME) / sizeof(PIECE_NAME[0])
				if (nodeName == PIECE_NAME[i]) {
					// Add the node to the appropriate position in the node matrix
					nodeMatrix[PIECE_STARTING_POSITION[i].x][PIECE_STARTING_POSITION[i].y][1] = node;
					break;
				}
			}
			Position t= parseCellName(nodeName);
			if ((t.x != -1) && (t.y != -1)) {
				nodeMatrix[t.x][t.y][0] = node;
			}
		}
		
		// Recursively traverse the children of the node
		std::vector<std::shared_ptr<Eng::Node>> children = node->getChildren();
		if (children.size()!=0) {
			for (auto& child : children) {
				traverseAndAddToNodeMatrix(child);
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
		std::cout << "\n pressed: "<<key << std::endl;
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
		case '4':
			eng.setActiveCamera(camera4);
			break;
		case '0':
			camera4.setUserLocalMatrix(cameraPosition[3][0], cameraPosition[3][1], cameraPosition[3][2],
				cameraPosition[3][3], cameraPosition[3][4], cameraPosition[3][5]);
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
			terminateApp();
			break;
		case 8: // ASCII code for Backspace
			cancel();
			break;

		case 'j':  // Left arrow

			// Move left by 1 unit
			camera4.setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(-1.0f, 0.0f, 0.0f)) * camera4.getLocalMatrix()); // Apply transformation
			break;
		
		case 'l':  // Right arrow

			 // Move right by 1 unit
			camera4.setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(1.0f, 0.0f, 0.0f)) * camera4.getLocalMatrix()); // Apply transformation
			break;
		
		case 'i':  // Up arrow
		
			 // Move up by 1 unit
			camera4.setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 1.0f, 0.0f)) * camera4.getLocalMatrix()); // Apply transformation
			break;
		
		case 'k':  // Down arrow
		
			 // Move down by 1 unit
			camera4.setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -1.0f, 0.0f)) * camera4.getLocalMatrix()); // Apply transformation
			break;
		case 'n':
			break;
		}
	}
#pragma endregion

	/////////////////////
	// MOVEMENT LOGIC //
	/////////////////////
#pragma region Movement Logic
	void moveUp() { //+z world coordinates, +y chessboard coordinate
		if ((selectedObject != nullptr)) {
			isMoving = true;
			if (currentPosition.y + 1 < BOARD_SIZE) {
				currentPosition.y = currentPosition.y + 1;

				selectedObject->getParent()->removeChild(selectedObject); //remove moved pieces from the cell
				selectedObject->setParent(nodeMatrix[currentPosition.x][currentPosition.y][0]);
				nodeMatrix[currentPosition.x][currentPosition.y][0]->addChild(selectedObject);
			}
		}
	}

	void moveDown() { //-z world coordinates, -y chessboard coordinate
		if ((selectedObject != nullptr)) {
			isMoving = true;
			if (currentPosition.y - 1 >= 0) {
				currentPosition.y = currentPosition.y - 1;

				selectedObject->getParent()->removeChild(selectedObject); //remove moved pieces from the cell
				selectedObject->setParent(nodeMatrix[currentPosition.x][currentPosition.y][0]);
				nodeMatrix[currentPosition.x][currentPosition.y][0]->addChild(selectedObject);
			}
		}
	}

	void moveLeft() { //+x world coordinates, +x chessboard coordinate
		if ((selectedObject != nullptr)) {
			isMoving = true;
			if (currentPosition.x + 1 < BOARD_SIZE) {
				currentPosition.x = currentPosition.x + 1;

				selectedObject->getParent()->removeChild(selectedObject); //remove moved pieces from the cell
				selectedObject->setParent(nodeMatrix[currentPosition.x][currentPosition.y][0]);
				nodeMatrix[currentPosition.x][currentPosition.y][0]->addChild(selectedObject);
			}
		}
	}

	void moveRight() { //-x world coordinates, -x chessboard coordinate
		if ((selectedObject != nullptr)) {
			isMoving = true;
			if (currentPosition.x - 1 > 0) {
				currentPosition.x = currentPosition.x - 1;

				selectedObject->getParent()->removeChild(selectedObject); //remove moved pieces from the cell
				selectedObject->setParent(nodeMatrix[currentPosition.x][currentPosition.y][0]);
				nodeMatrix[currentPosition.x][currentPosition.y][0]->addChild(selectedObject);
			}
		}
	}

	void acceptMove() {
		if (isMoving) {
			nextPosition.x = currentPosition.x; nextPosition.y = currentPosition.y;

			int t_int = board[pastPosition.x][pastPosition.y];
			board[pastPosition.x][pastPosition.y] = EMPTY;
			board[nextPosition.x][nextPosition.y] = t_int;

			std::shared_ptr<Eng::Node> objectToRemove = nodeMatrix[nextPosition.x][nextPosition.y][1];
			nodeMatrix[pastPosition.x][pastPosition.y][1] = nullptr;
			nodeMatrix[nextPosition.x][nextPosition.y][1] = selectedObject;

			objectToRemove->getParent()->removeChild(objectToRemove);

			isMoving = false;
		}

		pastPosition = Position(-1, -1);
		currentPosition = Position(-1, -1);
		nextPosition = Position(-1, -1);
		selectedObject = nullptr;
		blinking = false;
	}
	void cancel() {

		selectedObject->getParent()->removeChild(selectedObject); //remove moved pieces from the cell
		selectedObject->setParent(nodeMatrix[pastPosition.x][pastPosition.y][0]);
		nodeMatrix[pastPosition.x][pastPosition.y][0]->addChild(selectedObject);

		pastPosition = Position(-1, -1);
		currentPosition = Position(-1, -1);
		nextPosition = Position(-1, -1);
		selectedObject = nullptr;
		blinking = false;
	}
#pragma endregion

	/////////////////////
	// HELPER FUNCTION //
	/////////////////////
#pragma region Helper Function
	void terminateApp() {
		EXIT = true;
	}



	Position parseCellName(const std::string& cellName) {
		// Regular expression to match "Cell_[A-Z]_[1-8]"
		std::regex pattern(R"(([a-h])([1-8]))");
		std::smatch match;

		if (std::regex_match(cellName, match, pattern)) {
			char column = match[1].str()[0]; // Extract the column letter (A-H)
			int row = std::stoi(match[2].str()); // Extract the row number (1-8)

			// Map column (a-h) to x (0-7)
			int x = column - 'a';

			// Map row (1-8) to y (0-7)
			int y = row - 1;

			return Position(x, y);
		}

		// If the string doesn't match the pattern, return an empty optional
		return Position(-1, -1);;
	}

	Position isNodeOnChessboard(int id) {
		for (int row = 0; row < BOARD_SIZE; row++) {
			for (int col = 0; col < BOARD_SIZE; col++) {
				if (nodeMatrix[row][col] != nullptr && nodeMatrix[row][col][1]->getID() == id) {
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

		// Cast the parent node to Mesh
		static Mesh* lamp_parent = (Mesh*)(eng.getList()->getObject(1)->getParent());
		// Cast the first child to Light
		std::shared_ptr<Eng::Light> light = std::dynamic_pointer_cast<Eng::Light>(lamp_parent->getChildren().at(0));
		if (!light) {
			std::cerr << "Failed to cast child to Eng::Light" << std::endl;
			return;
		}

		// Cast the second child to Mesh
		std::shared_ptr<Eng::Mesh> light_bulb = std::dynamic_pointer_cast<Eng::Mesh>(lamp_parent->getChildren().at(1));
		if (!light_bulb) {
			std::cerr << "Failed to cast child to Eng::Mesh" << std::endl;
			return;
		}
		
		static glm::vec4 light_bulbe_emission = light_bulb->getMaterial()->getEmission();

		if (blink) {
			light->setIntensity(0.0f);
			light_bulb->getMaterial()->setEmission(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
			blink = false;
		}
		else {
			light->setIntensity(7.0f);
			light_bulb->getMaterial()->setEmission(light_bulbe_emission);
			blink = true;
		}

		//random between 0.5 and 3 seconds
		int random = rand() % 2500 + 500;
		eng.startTimer(blinkLight, random);
	}

	void makeObjectBlink(std::shared_ptr<Eng::Node> obj) {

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

		// Use dynamic_pointer_cast to ensure obj is of the correct type
		auto meshObj = std::dynamic_pointer_cast<Mesh>(obj);
		if (meshObj) {
			meshObj->getMaterial()->setEmission(glm::vec4(blinkStep, blinkStep, blinkStep, 1.0f));
		}
		else {
			// Handle the error or log a warning
			std::cerr << "Error: The provided object is not a Mesh." << std::endl;
		}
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

	#pragma region RotatingCamera
	/*void rotateCamera() {
		static bool rotationSense = false;
		static float angle = 0.0f;
		glm::mat4 localMatrix = camera4.getLocalMatrix();
		float rotation = (rotationSense) ? -0.002f : 0.002f;

		localMatrix = glm::rotate_slow(localMatrix, rotation, glm::vec3(0.0f, 1.0f, 0.0f));
		camera4.setLocalMatrix(localMatrix);

		if (angle > 1.5)
			rotationSense = true;
		else if (angle < 0.0f)
			rotationSense = false;
		angle += rotation;

		// Restart timer
		eng.startTimer(rotateCamera, 10);
	}
	*/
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
   
   init(eng); 

   while (!EXIT) {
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



