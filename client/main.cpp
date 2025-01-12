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

// Library headers:
#include "main.h"
#include "engine.h"
#include "position.h"
#include "move.h"
#include <regex>
#include <random>

// C/C++:
#include <iostream>
#include <fstream>
#include <glm/gtx/string_cast.hpp>
#include <stack>

// Constants:
#define PLAYGROUND_SIZE 6
#define BLOCK_SIZE 2.25f
////////////////////////
// DECLARING FUNCTION //
////////////////////////
using namespace Eng;
#pragma region Declaring Function
Base& eng = Base::getInstance();

// Method to parse the cell name (e.g., "Cell_A_1") and return a Position object
Position parseCellName(const std::string& cellName);

// Method to determine if a node is on the chessboard based on its ID
Position isNodeOnChessboard(int id, int n = 1);

// set the board to starting state
void setBoard();

// Callback for handling keyboard input
void keyboardCallback(unsigned char key, int x, int y);

// Callback for handling special keyboard input
void specialCallback(int key, int x, int y);

// Callback for handling window resize events
void handleWindowResize(int w, int h);

// Method to get the clicked object on the chessboard
void getPickedObject(Node* n, bool mousePressed);

// Method to traverse the scene graph and add nodes to the node matrix
void traverseAndAddToNodeMatrix(List* list);

// Methods for moving chess pieces
void moveUp();
void moveDown();
void moveLeft();
void moveRight();

// Method for updating blinking effect
void updateBlinking(int value);

// Helper method to update object emission for blinking
void makeObjectBlink(Node* obj);

// Reset emmision if there is a selected pieces
void resetEmission();

// Method to handle chess piece movement acceptance
void acceptMove();

// Method to cancel chess piece movement
void cancel();
//
void saveMove(Node* node);


void undo();

void redo();

void togglePieces(Node* n = nullptr);

void togglePointLight();
void toggleSpotLight();

void setLightColor(const glm::vec3& color);



template <typename T>
T* findLight(Eng::List* node, std::string name);


// Method to update FPS counter
void updateFPS(int value);

void rotateCamera(int value);
void rotateLigth(int value);

std::string  getSeparator();

void loadScene();
void loadCameras();

void resetGame();

void runTests();

#pragma endregion

bool EXIT = false;
bool hideHUD = false;

//".." + getSeparator() +
std::string pathName = "scene" + getSeparator() + "scene.ovo";

// Initial window
std::string title = "Chess";
int width = 640;
int height = 480;

// Fps calculation
int fc;
int fps;

// Object blinking vars
Node* pickedObject = nullptr;
std::string pickedObjectName{};

glm::vec4 lastObjectEmission;
static float range = .5f;
static float step = .01f;
static float blinkStep = 0.0f;
bool blink = false;
bool blinkerTimerStarted = false;

bool blinking = false;

int toggledBlackView = 1;
Camera c1{ "camera1" };
Camera c2{ "camera2" };
Camera c3{ "camera3" };
Camera c4{ "camera4" };
Camera c5{ "camera5" };

bool isPointOn = true;
bool isSpotOn = false;
//DirectionalLight* point = nullptr;
PointLight* point = nullptr; //TODO: make parent rotate Parent: Sun
Node* sun = nullptr;
SpotLight* spot1 = nullptr;
SpotLight* spot2 = nullptr;
SpotLight* spot3 = nullptr;

Position pastPosition{ -1,-1 };
Position currentPosition{ -1,-1 };
Position nextPosition{ -1,-1 };
bool isMoving = false;
Node* toggledPiece = nullptr;

std::stack<Move> undoStack;
std::stack<Move> redoStack;


#pragma region Chess
//BOARD

// Define the initial positions for chess pieces on an 8x8 board
const int BOARD_SIZE = 8;

const int TILE_SIZE = 10;

const int EMPTY = 0;
const int WHITE_KING = 1, WHITE_QUEEN = 2, WHITE_ROOK = 3, WHITE_BISHOP = 4, WHITE_KNIGHT = 5, WHITE_PAWN = 6;
const int BLACK_KING = -1, BLACK_QUEEN = -2, BLACK_ROOK = -3, BLACK_BISHOP = -4, BLACK_KNIGHT = -5, BLACK_PAWN = -6;

// Offset vector for chessboard positioning
const glm::vec3 OFFSET_CHESSBOARD_PICES{ -4.0f, 0.0f, -4.0f };

// Matrix for chessboard positions (0 = empty, positive numbers = white, negative numbers = black)
				//x-a,b,c,d,e,f,g,h				//y-1,2,3,4,5,6,7,8
const int base_board[BOARD_SIZE][BOARD_SIZE] = {
	{ WHITE_ROOK, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_ROOK },
	{ WHITE_KNIGHT, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_KNIGHT },
	{ WHITE_BISHOP, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_BISHOP },
	{ WHITE_QUEEN, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_QUEEN },
	{ WHITE_KING, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_KING },
	{ WHITE_BISHOP, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_BISHOP },
	{ WHITE_KNIGHT, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_KNIGHT },
	{ WHITE_ROOK, WHITE_PAWN, EMPTY, EMPTY, EMPTY, EMPTY, BLACK_PAWN, BLACK_ROOK }
};

int board[BOARD_SIZE][BOARD_SIZE];

//


// Node matrix for chessboard pieces //0 cell 1 pieces 2 base setup
static Node* nodeMatrix[BOARD_SIZE][BOARD_SIZE][3] = { nullptr };

// Models for each piece type
const std::string PIECE_NAME[] = {
	 "white_king", "white_queen", "white_rook_1","white_rook_2", "white_knight_1", "white_knight_2","white_bishop_1", "white_bishop_2",
	  "white_pawn_1", "white_pawn_2", "white_pawn_3", "white_pawn_4", "white_pawn_5", "white_pawn_6", "white_pawn_7", "white_pawn_8",
	 "black_king", "black_queen", "black_rook_1", "black_rook_2", "black_knight_1", "black_knight_2", "black_bishop_1", "black_bishop_2",
	  "black_pawn_1", "black_pawn_2", "black_pawn_3", "black_pawn_4", "black_pawn_5", "black_pawn_6", "black_pawn_7", "black_pawn_8"
};
// Models for each piece type
const Position PIECE_STARTING_POSITION[] = {
	Position(4,0), Position(3,0), Position(0,0), Position(7,0), Position(1,0), Position(6,0), Position(2,0), Position(5,0),
	Position(0,1), Position(1,1), Position(2,1), Position(3,1), Position(4,1), Position(5,1), Position(6,1), Position(7,1),

	Position(4,7), Position(3,7), Position(0,7), Position(7,7), Position(1,7), Position(6,7), Position(2,7), Position(5,7),
	Position(0,6), Position(1,6), Position(2,6), Position(3,6), Position(4,6), Position(5,6), Position(6,6), Position(7,6)

};
/////////////////////
// MOVEMENT LOGIC //
/////////////////////
#pragma region Movement Logic
void moveUp() { //+y chessboard coordinate
	if ((pickedObject != nullptr)) {
		if (!isMoving) {
			pastPosition.x = currentPosition.x; pastPosition.y = currentPosition.y;
		}
		isMoving = true;
		if (currentPosition.y + 1 < BOARD_SIZE) {
			currentPosition.y = currentPosition.y + 1;



			pickedObject->getParent()->removeChild(pickedObject); //remove moved pieces from the cell
			pickedObject->setParent(nodeMatrix[currentPosition.x][currentPosition.y][0]);

			if (currentPosition != pastPosition) {
				togglePieces(nodeMatrix[currentPosition.x][currentPosition.y][1]);
			}
			else {
				togglePieces();
			}
			nodeMatrix[currentPosition.x][currentPosition.y][0]->addChild(pickedObject);


		}
	}
}

void moveDown() { //-z world coordinates, -y chessboard coordinate
	if ((pickedObject != nullptr)) {
		if (!isMoving) {
			pastPosition.x = currentPosition.x; pastPosition.y = currentPosition.y;
		}
		isMoving = true;
		if (currentPosition.y - 1 >= 0) {
			currentPosition.y = currentPosition.y - 1;

			pickedObject->getParent()->removeChild(pickedObject); //remove moved pieces from the cell
			pickedObject->setParent(nodeMatrix[currentPosition.x][currentPosition.y][0]);

			if (currentPosition != pastPosition) {
				togglePieces(nodeMatrix[currentPosition.x][currentPosition.y][1]);
			}
			else {
				togglePieces();
			}
			nodeMatrix[currentPosition.x][currentPosition.y][0]->addChild(pickedObject);
		}
	}
}

void moveLeft() { //+x world coordinates, +x chessboard coordinate
	if ((pickedObject != nullptr)) {
		if (!isMoving) {
			pastPosition.x = currentPosition.x; pastPosition.y = currentPosition.y;
		}
		isMoving = true;
		if (currentPosition.x - 1 >= 0) {
			currentPosition.x = currentPosition.x - 1;

			pickedObject->getParent()->removeChild(pickedObject); //remove moved pieces from the cell
			pickedObject->setParent(nodeMatrix[currentPosition.x][currentPosition.y][0]);

			if (currentPosition != pastPosition) {
				togglePieces(nodeMatrix[currentPosition.x][currentPosition.y][1]);
			}
			else {
				togglePieces();
			}
			nodeMatrix[currentPosition.x][currentPosition.y][0]->addChild(pickedObject);
		}
	}
}

void moveRight() { //-x world coordinates, -x chessboard coordinate
	if ((pickedObject != nullptr)) {
		if (!isMoving) {
			pastPosition.x = currentPosition.x; pastPosition.y = currentPosition.y;
		}
		isMoving = true;
		if (currentPosition.x + 1 < BOARD_SIZE) {
			currentPosition.x = currentPosition.x + 1;

			pickedObject->getParent()->removeChild(pickedObject); //remove moved pieces from the cell
			pickedObject->setParent(nodeMatrix[currentPosition.x][currentPosition.y][0]);
			if (currentPosition != pastPosition) {
				togglePieces(nodeMatrix[currentPosition.x][currentPosition.y][1]);
			}
			else {
				togglePieces();
			}
			nodeMatrix[currentPosition.x][currentPosition.y][0]->addChild(pickedObject);
		}
	}
}

void acceptMove() {
	if (pickedObject != nullptr) {
		if (isMoving) {
			nextPosition.x = currentPosition.x;
			nextPosition.y = currentPosition.y;

			if (pastPosition.x >= 0 && pastPosition.y >= 0 &&
				nextPosition.x >= 0 && nextPosition.y >= 0) {

				nextPosition.x = currentPosition.x;
				nextPosition.y = currentPosition.y;

				int t_int = board[pastPosition.x][pastPosition.y];
				board[pastPosition.x][pastPosition.y] = EMPTY;
				board[nextPosition.x][nextPosition.y] = t_int;

				Node* objectToRemove = nodeMatrix[nextPosition.x][nextPosition.y][1];
				nodeMatrix[pastPosition.x][pastPosition.y][1] = nullptr;
				nodeMatrix[nextPosition.x][nextPosition.y][1] = pickedObject;

				if (objectToRemove && objectToRemove->getParent()) {
					objectToRemove->getParent()->removeChild(objectToRemove);
				}

				isMoving = false;
				saveMove(objectToRemove);
				while (!redoStack.empty()) {
					redoStack.pop();
				}
			}

		}
		resetEmission();
		pickedObject = nullptr;
		toggledPiece = nullptr;
		pastPosition.x = currentPosition.x; pastPosition.y = currentPosition.y;
		nextPosition.x = -1; nextPosition.y = -1;
		blinking = false;
	}

}

void cancel() {
	if (pickedObject != nullptr && isMoving) {
		pickedObject->getParent()->removeChild(pickedObject); //remove moved pieces from the cell
		pickedObject->setParent(nodeMatrix[pastPosition.x][pastPosition.y][0]);

		nodeMatrix[pastPosition.x][pastPosition.y][0]->addChild(pickedObject);


		togglePieces();
		//
		resetEmission();
		pickedObject = nullptr;
		//
		currentPosition.x = pastPosition.x;
		currentPosition.y = pastPosition.y;
		nextPosition.x = -1; nextPosition.y = -1;
		blinking = false;
		isMoving = false;
	}
}

void saveMove(Node* node) {

	Move currentMove{};
	currentMove.setFrom(pastPosition);
	currentMove.setTo(nextPosition);
	currentMove.setEatenPiece(node);
	currentMove.saveBoard(board);
	undoStack.push(currentMove);
}

void undo()
{
	if (undoStack.empty()) {
		return;
	}
	// Restore the last state from the undo stack
	Move lastMove = undoStack.top();
	undoStack.pop();

	// save status in redo
	Move currentMove{};
	currentMove.setFrom(lastMove.getTo());
	currentMove.setTo(lastMove.getFrom());
	currentMove.setEatenPiece(lastMove.getEatenPiece());
	currentMove.saveBoard(board);
	redoStack.push(currentMove);

	//restore board
	for (int i = 0; i < BOARD_SIZE; ++i) {
		for (int j = 0; j < BOARD_SIZE; ++j) {
			board[i][j] = lastMove.board[i][j];
		}
	}

	//restore nodematrix
	Node* objectToMove = nodeMatrix[lastMove.getTo().x][lastMove.getTo().y][1];
	nodeMatrix[lastMove.getTo().x][lastMove.getTo().y][1] = lastMove.getEatenPiece();
	nodeMatrix[lastMove.getFrom().x][lastMove.getFrom().y][1] = objectToMove;

	//position the moved piece on the board
	objectToMove->getParent()->removeChild(objectToMove);
	objectToMove->setParent(nodeMatrix[lastMove.getFrom().x][lastMove.getFrom().y][0]);

	if (lastMove.getEatenPiece() != nullptr) {
		lastMove.getEatenPiece()->setParent(nodeMatrix[lastMove.getTo().x][lastMove.getTo().y][0]);
		eng.addNode(lastMove.getEatenPiece());
	}
	//
	isMoving = false;
	resetEmission();
	pickedObject = nullptr;
	toggledPiece = nullptr;
	currentPosition.x = pastPosition.x; currentPosition.y = pastPosition.y;
	nextPosition.x = -1; nextPosition.y = -1;
	blinking = false;
}

void redo()
{
	if (redoStack.empty()) {
		return;
	}
	// Restore the last state from the undo stack
	Move lastMove = redoStack.top();
	redoStack.pop();

	//restore board
	for (int i = 0; i < BOARD_SIZE; ++i) {
		for (int j = 0; j < BOARD_SIZE; ++j) {
			board[i][j] = lastMove.board[i][j];
		}
	}

	//restore nodematrix
	Node* objectToMove = nodeMatrix[lastMove.getTo().x][lastMove.getTo().y][1];
	nodeMatrix[lastMove.getTo().x][lastMove.getTo().y][1] = nullptr;
	nodeMatrix[lastMove.getFrom().x][lastMove.getFrom().y][1] = objectToMove;

	objectToMove->setParent(nodeMatrix[lastMove.getFrom().x][lastMove.getFrom().y][0]);
	if (lastMove.getEatenPiece() != nullptr) {
		eng.removeNodeByID(lastMove.getEatenPiece()->getId());
	}

	Move currentMove{};
	currentMove.setFrom(lastMove.getTo());
	currentMove.setTo(lastMove.getFrom());
	currentMove.setEatenPiece(lastMove.getEatenPiece());
	undoStack.push(currentMove);
	//
	isMoving = false;
	resetEmission();
	pickedObject = nullptr;
	toggledPiece = nullptr;
	pastPosition.x = -1; pastPosition.y = -1;
	currentPosition.x = -1; currentPosition.y = -1;
	nextPosition.x = -1; nextPosition.y = -1;
	blinking = false;
}

void togglePieces(Node* n) {
	if (toggledPiece != nullptr) {
		eng.addNode(toggledPiece);
		toggledPiece = nullptr;
	}
	if (n != nullptr) {
		eng.removeNodeByID(n->getId());
		toggledPiece = n;
	}
}
#pragma endregion

#pragma endregion


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 /////////////////////
 // #HELPER METHODS //
 /////////////////////
#pragma region Helper Methods
// Get the right separator depending on the OS this program runs on
std::string getSeparator() {
#ifdef _WIN32
	return "\\";
#else
	return "/";
#endif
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

Position isNodeOnChessboard(int id, int n) {
	for (int row = 0; row < BOARD_SIZE; row++) {
		for (int col = 0; col < BOARD_SIZE; col++) {
			if (nodeMatrix[row][col][n] != nullptr && nodeMatrix[row][col][1]->getId() == id) {
				return Position(row, col);
			}
		}
	}
	return Position(-1, -1); // Return invalid position if not found
}

void setBoard() {
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			board[i][j] = base_board[i][j];
		}
	}
}

void makeObjectBlink(Node* obj) {
	try {
		step = 0.05f;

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
		if (obj != nullptr) ((Mesh*)obj)->getMaterial()->setEmission(glm::vec4(blinkStep, blinkStep, blinkStep, 1.0f));
	}
	catch (...) {
		std::cout << "makeObjectBlink" << std::endl;
	}
}

void resetEmission() {
	if (pickedObject != nullptr) {
		Mesh* mesh = dynamic_cast<Mesh*>(pickedObject);
		if (mesh != nullptr) {
			mesh->getMaterial()->setEmission(lastObjectEmission);
		}
	}
}

void updateBlinking(int value) {
	makeObjectBlink(pickedObject);
	eng.startTimer(updateBlinking, 10);
}

void handleWindowResize(int w, int h) {
	width = w;
	height = h;
	eng.reshapeCallback(w, h);
}

void updateFPS(int value) {
	fps = fc;
	fc = 0;
	eng.startTimer(updateFPS, 1000);
}
void rotateCamera(int value) {
	static bool rotationSense = false;
	static float angle = 0.0f;
	glm::mat4 currentTransform = c4.getTransform();
	float rotation = (rotationSense) ? -0.01f : 0.01f;

	currentTransform = glm::rotate_slow(currentTransform, rotation, glm::vec3(0.0f, 1.0f, 0.0f));
	c4.setTransform(currentTransform);

	if (angle > 1)
		rotationSense = true;
	else if (angle < -0.7)
		rotationSense = false;
	angle += rotation;

	// Restart timer
	eng.startTimer(rotateCamera, 25);
}

void rotateLigth(int value) {
	static bool rotationSense = false;
	static float angle = 0.0f;

	glm::mat4 currentTransform = sun->getTransform();
	float rotation = 0.05f;

	currentTransform = glm::rotate_slow(currentTransform, rotation, glm::vec3(0.0f, 0.0f, 1.0f));
	sun->setTransform(currentTransform);

	angle += rotation;

	// Restart timer
	eng.startTimer(rotateLigth, 25);
}





#pragma endregion



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////
// CALLBACKS //
///////////////
#pragma region Callbacks
/**
 * This callback gets invoked when a special character on the keyboard gets pressed.
 * @param key pressed keyboard key as integer
 * @param x mouse x position relative to the window when the key gets pressed
 * @param y mouse y position relative to the window when the key gets pressed
 */
void specialCallback(int key, int x, int y) {
	eng.postWindowRedisplay();
}

void keyboardCallback(unsigned char key, int x, int y) {
	switch (key) {
	case '1':
		toggledBlackView = 1;
		eng.setActiveCamera(&c1);
		break;
	case '2':
		toggledBlackView = 2;
		eng.setActiveCamera(&c2);
		break;
	case '3':
		toggledBlackView = 3;
		eng.setActiveCamera(&c3);
		break;
	case '4':
		toggledBlackView = 2;
		eng.setActiveCamera(&c4);
		break;
	case '5':
		toggledBlackView = 2;
		eng.setActiveCamera(&c5);
		break;

	case 'w':
	case 'W':
		switch (toggledBlackView)
		{
		case 1:
			if (pickedObjectName == "white")
				moveRight();
			else if (pickedObjectName == "black")
				moveRight();
			break;
		case 2:
			moveUp();
			break;
		case 3:
			moveDown();
		default:
			break;
		}
		break;

	case 's':
	case 'S':
		switch (toggledBlackView)
		{
		case 1:
			if (pickedObjectName == "white")
				moveLeft();
			else if (pickedObjectName == "black")
				moveLeft();
			break;
		case 2:
			moveDown();
			break;
		case 3:
			moveUp();
		default:
			break;
		}
		break;

	case 'a':
	case 'A':
		switch (toggledBlackView)
		{
		case 1:
			if (pickedObjectName == "white")
				moveUp();
			else if (pickedObjectName == "black")
				moveUp();
			break;
		case 2:
			moveLeft();
			break;
		case 3:
			moveRight();
		default:
			break;
		}
		break;

	case 'd':
	case 'D':
		switch (toggledBlackView)
		{
		case 1:
			if (pickedObjectName == "white")
				moveDown();
			else if (pickedObjectName == "black")
				moveDown();
			break;
		case 2:
			moveRight();
			break;
		case 3:
			moveLeft();
		default:
			break;
		}
		break;
	case 'o':
	case 'O':
		togglePointLight();
		break;
	case 'f':
	case 'F':
		toggleSpotLight();//togglePointLight
		break;
	case 'r':
	case 'R':
		setLightColor(glm::vec3(1.0f, 0.0f, 0.0f));
		break;
	case 'g':
	case 'G':
		setLightColor(glm::vec3(0.0f, 1.0f, 0.0f));
		break;
	case 'b':
	case 'B':
		setLightColor(glm::vec3(0.0f, 0.0f, 1.0f));
		break;
	case 'v':
	case 'V':
		setLightColor(glm::vec3(0.8f, 0.8f, 0.8f));
		break;
	case ' ': // Spacebar key
		acceptMove();
		break;
	case 27: // ESC key ASCII code
		EXIT = true;
		break;
	case 8: // ASCII code for Backspace
		cancel();
		break;
	case 'h':
	case 'H':
		hideHUD = !hideHUD;
		break;
	case 'n':
	case 'N':
		resetGame();
		break;
	case 'z':
	case 'Z':
		undo();
		break;
	case 'y':
	case 'Y':
		redo();
		break;
	}
	eng.postWindowRedisplay();
}

void togglePointLight() {
	if (isPointOn) {
		point->setIntensity(0.0f);
		isPointOn = false;
		return;
	}

	point->setIntensity(2.0f);
	isPointOn = true;
}

void toggleSpotLight() {
	if (isSpotOn) {
		spot1->setCutoff(0.0f);
		spot2->setCutoff(0.0f);
		spot3->setCutoff(0.0f);
		isSpotOn = false;
		return;
	}

	spot1->setCutoff(40.0f);
	spot2->setCutoff(40.0f);
	spot3->setCutoff(40.0f);
	isSpotOn = true;
}

void setLightColor(const glm::vec3& color) {
	spot1->setColor(color);
	spot2->setColor(color);
	spot3->setColor(color);
}

void getPickedObject(Node* n, bool mousePressed) {

	try {
		if (n != nullptr && mousePressed) {
			Position p = isNodeOnChessboard(n->getId());
			std::cout << n->getName() << std::endl;
			if ((p.x != -1) && (p.y != -1)) {

				if (isMoving) {
					cancel();
				}
				currentPosition = p;


				if (pickedObject != nullptr) {
					Mesh* mesh = dynamic_cast<Mesh*>(pickedObject);
					if (mesh != nullptr) {
						mesh->getMaterial()->setEmission(lastObjectEmission);
					}
				}
				Mesh* newMesh = dynamic_cast<Mesh*>(n);
				if (newMesh != nullptr) {
					lastObjectEmission = newMesh->getMaterial()->getEmission();
					pickedObject = n;
					pickedObjectName = pickedObject->getName().substr(0, 5);
				}

				// Start blinker timer if it isn't already running

				if (!blinkerTimerStarted) {
					eng.startTimer(updateBlinking, 10);
					blinkerTimerStarted = true;
				}
			}
		}

	}
	catch (const std::exception& e) {
		std::cerr << "Exception occurred: " << e.what() << std::endl;
	}
	catch (...) {
		std::cerr << "Unknown exception occurred!" << std::endl;
	}
}
#pragma endregion




/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////
// LOADING FUNCTIONS //
///////////////////////
#pragma region Initialization and Loading
void loadScene() {
	eng.loadScene(pathName);
}

void traverseAndAddToNodeMatrix(List* list) {
	size_t length = sizeof(PIECE_NAME) / sizeof(PIECE_NAME[0]);

	Node* node;
	int i = 0;
	node = list->getObject(i);

	while (node != NULL) {
		// Check if the node matches any of the piece names
		std::string nodeName = node->getName();
		for (int i = 0; i < length; ++i) {
			if (nodeName == PIECE_NAME[i]) {
				// Add the node to the appropriate position in the node matrix
				nodeMatrix[PIECE_STARTING_POSITION[i].x][PIECE_STARTING_POSITION[i].y][1] = node;
				nodeMatrix[PIECE_STARTING_POSITION[i].x][PIECE_STARTING_POSITION[i].y][2] = node;
				std::cout << PIECE_NAME[i] << std::endl;

				Mesh* mesh = dynamic_cast<Mesh*>(node);
				if (mesh) {
					Material* material = dynamic_cast<Material*>(mesh->getMaterial());
					if (material) {
						/*
						if (i < 16) {
							//White-> red
							material->setColor(glm::vec3(0.1f, 0.001f, 0.001f));
							material->setShininess(10);
						}
						else {
							//black-> blue
							glm::vec3 blue = glm::vec3(0.003f, 0.003f, 0.3f);
							material->setColor(blue);
						}
						*/
					}
				}
				break;
			}
		}
		Position t = parseCellName(nodeName);
		if ((t.x != -1) && (t.y != -1)) {
			nodeMatrix[t.x][t.y][0] = node;

			Mesh* mesh = dynamic_cast<Mesh*>(node);
			if (mesh) {
				Material* material = dynamic_cast<Material*>(mesh->getMaterial());
				if (material) {
					//glm::vec3 color = material->getAmbient();
					//material->setColor(color);
					//material->setShininess(0.0f);
					//material->setAmbient(glm::vec4(color, 0.0f));
					//material->setDiffuse(glm::vec4(color, 0.0f));
					//material->setShininess(0.0f);

					glm::vec4 color = glm::vec4(0);
					//color = glm::vec4(material->getAmbient());
					color[3] = 1.0f;
					//material->setAmbient(color);
					//color = glm::vec4(material->getDiffuse());
					color[3] = 0.5f;
					material->setDiffuse(color);
					//color = glm::vec4(material->getSpecular());
					color[3] = 1.0f;
					//material->setSpecular(color);

				}
			}

			/*
			if (nodeName == "Window") {
				Mesh* mesh = dynamic_cast<Mesh*>(node);
				if (mesh) {
					Material* material = dynamic_cast<Material*>(mesh->getMaterial());
					if (material) {
						//glm::vec3 color = material->getAmbient();
						//material->setColor(color);
						//material->setShininess(0.0f);
						//material->setAmbient(glm::vec4(color, 0.0f));
						//material->setDiffuse(glm::vec4(color, 0.0f));
						//material->setShininess(0.0f);

						glm::vec4 color = glm::vec4(0);
						//color = glm::vec4(material->getAmbient());
						color[3] = 1.0f;
						//material->setAmbient(color);
						//color = glm::vec4(material->getDiffuse());
						color[3] = 0.5f;
						material->setDiffuse(color);
						//color = glm::vec4(material->getSpecular());
						color[3] = 1.0f;
						//material->setSpecular(color);
					}
				}
			}
			*/
		}
		i++;
		node = list->getObject(i);
	}
}



//CAMERA
void loadCameras() {
	c1.setUserTransform(0.0f, 0.0f, -1.0f, -90.0f, 0, -90.0f);
	c2.setUserTransform(0.024, 1.2f, 1, -70, 0.0f, 0);
	c3.setUserTransform(0.024, 1.2f, -3, 70, 180.0f, 0);
	c4.setUserTransform(0, 0, 15.0f, 00.0f, -10.0f, -30.0f);
	c5.setUserTransform(0, 0, 15.0f, 00.0f, 0.0f, 0.0f);
	glm::mat4 matrix = c4.getTransform();
	c4.setTransform(glm::rotate(matrix, glm::radians(30.0f), glm::vec3(matrix[2])));

	eng.setActiveCamera(&c1);
}

template <typename T>
T* findLight(Eng::List* node, std::string name) {
	if (!node) return nullptr;

	// Retrieve the object by name
	Eng::Node* object = node->getObjectByName(name);
	if (!object) return nullptr;

	// Attempt to cast the object to the desired type
	return dynamic_cast<T*>(object);
}

void resetGame()
{

	while (!redoStack.empty()) {
		redoStack.pop();
	}

	while (!undoStack.empty()) {
		undoStack.pop();
	}

	resetEmission();

	pickedObject = nullptr;
	pickedObjectName = "";
	blinking = false;


	pastPosition.x = -1; pastPosition.y = -1;
	currentPosition.x = -1; currentPosition.y = -1;
	nextPosition.x = -1; nextPosition.y = -1;
	isMoving = false;
	toggledPiece = nullptr;

	setBoard();

	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			//reset cell
			if (nodeMatrix[i][j][1] != nullptr) {
				nodeMatrix[i][j][0]->removeChild(nodeMatrix[i][j][1]);
			}

			if (nodeMatrix[i][j][2] != nullptr) {
				nodeMatrix[i][j][0]->addChild(nodeMatrix[i][j][2]);
			}

			if (nodeMatrix[i][j][2] != nullptr) {
				nodeMatrix[i][j][2]->setParent(nodeMatrix[i][j][0]);
			}
			nodeMatrix[i][j][1] = nodeMatrix[i][j][2];
		}
	}

}


void init() {
	eng.setZBufferUsage(true);
	eng.init("Chess", width, height);

	setBoard();

	loadCameras();
	loadScene();

	List* list = eng.getList();

	//point = findLight<DirectionalLight>(list, std::string("Point"));
	point = findLight<PointLight>(list, std::string("Point"));
	sun = point->getParent();
	point->setIntensity(2.0f);
	spot1 = findLight<SpotLight>(list, std::string("Spot"));;
	spot2 = findLight<SpotLight>(list, std::string("Spot.001"));;
	spot3 = findLight<SpotLight>(list, std::string("Spot.002"));;

	traverseAndAddToNodeMatrix(list);

	for (int y = 7; y >= 0; y--) {
		for (int x = 0; x < 8; x++) {
			std::cout << nodeMatrix[x][y][0]->getName() << " ";
		}
		std::cout << std::endl;
	}


	eng.setKeyboardCallback(keyboardCallback);
	eng.setWindowResizeHandler(handleWindowResize);
	eng.setSpecialCallback(specialCallback);
	eng.setObjectPickedCallback(getPickedObject);

	eng.setBackgroundColor(0.01f, 0.01f, 0.3f, 1.0f);
	eng.start();
	eng.startTimer(updateFPS, 1000);
}
#pragma endregion

void runTests() {
	std::cout << "Running all tests..." << std::endl;
	Object::test();
	std::cout << "Object tests passed!" << std::endl;

	Node::test();
	std::cout << "Node tests passed!" << std::endl;

	List::test();
	std::cout << "List tests passed!" << std::endl;

	Mesh::test();
	std::cout << "Mesh tests passed!" << std::endl;

	Camera::test();
	std::cout << "Camera tests passed!" << std::endl;

	Material::test();
	std::cout << "Material tests passed!" << std::endl;

	Texture::test();
	std::cout << "Texture tests passed!" << std::endl;

	Light::test();
	std::cout << "Ligth tests passed!" << std::endl;

	DirectionalLight::test();
	std::cout << "DirectionalLight tests passed!" << std::endl;

	PointLight::test();
	std::cout << "PointLight tests passed!" << std::endl;

	SpotLight::test();
	std::cout << "SpotLight tests passed!" << std::endl;

	std::cout << "All tests completed successfully!" << std::endl;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////
// MAIN //
//////////

/**
 * Application entry point.
 * @param argc number of command-line arguments passed
 * @param argv array containing up to argc passed arguments
 * @return error code (0 on success, error code otherwise)
 */
int main(int argc, char* argv[])
{
	// Credits:
	std::cout << "Client application Chess: Paolo Aquino, Alex Petralli (C) SUPSI" << std::endl;
	std::cout << std::endl;
	init();

	runTests();

	eng.startTimer(rotateCamera, 10);
	eng.startTimer(rotateLigth, 10);
	float i = 15.0f;
	int j = 1;

	while (!EXIT) {
		eng.update();
		j = 0;
		if (hideHUD) {
			eng.writeOnScreen("Commands: [H] to hide", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(10.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[1]: Top view", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[2]: White view", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[3]: Black view", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[4]: Moving camera", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[5]: Extern camera", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[SPACE]: Confirm move", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[BACKSPACE]: Cancle move", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[WASD]: Move selected piece", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[Z]: Undo move", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[Y]: Redo move", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[O]: toggle point ligth", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[F]: toggle spot ligth", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[R]: set ligth color red", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[G]: set ligth color gree", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[B]: set ligth color blue", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[V]: set ligth color white", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[Esc]: close app", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
		}
		else {
			eng.writeOnScreen("Press [H] to show commands", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(10.0f, height - i * (++j)), 6);
			eng.writeOnScreen("[Esc]: close app", glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(20.0f, height - i * (++j)), 6);
		}

		eng.writeOnScreen("FPS: " + std::to_string(fps), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(width - 80.0f, height - 15.0f), 6);

		eng.refreshAndSwapBuffers();
		fc++;
	}


	// Free engine
	eng.free();
	return 0;
}
