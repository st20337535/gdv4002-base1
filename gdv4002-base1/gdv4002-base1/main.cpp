#include "Engine.h"
#include "Keys.h"
#include "Player.h"
#include "Asteroid.h"
#include <bitset>

// Function prototypes

void handleUpdate(GLFWwindow*, double);
void handleKeyboard(GLFWwindow*, int, int, int, int);

// Global Variables

std::bitset<5> keys { 0x0 };

int main(void) {
	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002", 756, 756);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	// Seed random number generator
	srand(time(0));

	//
	// Setup game scene objects here
	//

	// Create player

	GLuint playerTexture = loadTexture("Resources\\Textures\\player1_ship.png", TextureProperties::NearestFilterTexture());

	Player* mainPlayer = new Player(
		glm::vec2(0.0f, 0.0f),
		0.0f,
		glm::vec2(1.0f, 1.0f),
		playerTexture,
		1.0f
	);

	addObject("player", mainPlayer);

	// Create asteroid

	for (int i = 0; i < 3; i++)
		spawnAsteroid();
	
	//
	// Set callback functions
	//
	setUpdateFunction(handleUpdate, false);
	setKeyboardHandler(handleKeyboard);

	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}

void handleUpdate(GLFWwindow* window, double tDelta) {
	
}

void handleKeyboard(GLFWwindow* window, int key, int scancode, int action, int mods) {
	bool isPressed = action == GLFW_PRESS;
	bool isKeyAction = isPressed || action == GLFW_RELEASE;
	if (!isKeyAction) return;

	switch (key) {
		case GLFW_KEY_ESCAPE:
			glfwSetWindowShouldClose(window, true);
			break;
		case GLFW_KEY_W:
			keys[Key::W] = isPressed;
			break;
		case GLFW_KEY_S:
			keys[Key::S] = isPressed;
			break;
		case GLFW_KEY_A:
			keys[Key::A] = isPressed;
			break;
		case GLFW_KEY_D:
			keys[Key::D] = isPressed;
			break;
		case GLFW_KEY_SPACE:
			keys[Key::SPACE] = isPressed;
			break;
	}
}