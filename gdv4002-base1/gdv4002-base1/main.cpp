#include "Engine.h"
#include "Keys.h"
#include "CullingManager.h"
#include "AsteroidManager.h"
#include "Player.h"
#include "Asteroid.h"
#include <bitset>

// Function prototypes

void handleUpdate(GLFWwindow*, double);
void handleKeyboard(GLFWwindow*, int, int, int, int);
void drawImGui(GLFWwindow*);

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

	// Initialise singletons

	AsteroidManager::instance = new AsteroidManager();
	CullingManager::instance = new CullingManager();
	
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

	for (int i = 0; i < 5; i++)
		AsteroidManager::instance->spawn();
	
	//
	// Set callback functions
	//
	setUpdateFunction(handleUpdate, false);
	setKeyboardHandler(handleKeyboard);
	setImGuiFunction(drawImGui);

	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}

void handleUpdate(GLFWwindow* window, double tDelta) {
	CullingManager::instance->process();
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

void drawImGui(GLFWwindow* window) {
	Player* player = (Player*)getObject("player");
	if (player == nullptr) return;

	ImGui::Spacing();

	ImGui::Text("Objects: %d", getTotalObjectCount());

	ImGui::Spacing();

	glm::vec2 velocity = player->getVelocity();
	ImGui::Text("Angle: %.2f (%.2fdeg)", player->orientation, fmodf(glm::degrees(player->orientation), 360.0f));
	ImGui::Text("Position: (%.3f,%.3f)", player->position.x, player->position.y);
	ImGui::Text("Velocity: (%.3f,%.3f)", velocity.x, velocity.y);
}